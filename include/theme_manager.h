#pragma once

#include <QColor>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMap>
#include <QObject>
#include <QSettings>
#include <QStandardPaths>
#include <QStringList>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

struct ThemeColors {
  QColor background;
  QColor surface;
  QColor surfaceHover;
  QColor surfaceActive;
  QColor border;
  QColor text;
  QColor textMuted;
  QColor textDim;
  QColor accent;
  QColor selection;
  QColor selectionText;
  QColor danger;
};

class ThemeManager : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON

  Q_PROPERTY(QString currentTheme READ currentTheme WRITE setCurrentTheme NOTIFY
                 themeChanged)
  Q_PROPERTY(
      QStringList availableThemes READ availableThemes NOTIFY themesChanged)
  Q_PROPERTY(int editorFontSize READ editorFontSize WRITE setEditorFontSize
                 NOTIFY editorFontSizeChanged)
  Q_PROPERTY(bool vimMode READ vimMode WRITE setVimMode NOTIFY vimModeChanged)

  Q_PROPERTY(QColor background READ background NOTIFY themeChanged)
  Q_PROPERTY(QColor surface READ surface NOTIFY themeChanged)
  Q_PROPERTY(QColor surfaceHover READ surfaceHover NOTIFY themeChanged)
  Q_PROPERTY(QColor surfaceActive READ surfaceActive NOTIFY themeChanged)
  Q_PROPERTY(QColor border READ border NOTIFY themeChanged)
  Q_PROPERTY(QColor text READ text NOTIFY themeChanged)
  Q_PROPERTY(QColor textMuted READ textMuted NOTIFY themeChanged)
  Q_PROPERTY(QColor textDim READ textDim NOTIFY themeChanged)
  Q_PROPERTY(QColor accent READ accent NOTIFY themeChanged)
  Q_PROPERTY(QColor selection READ selection NOTIFY themeChanged)
  Q_PROPERTY(QColor selectionText READ selectionText NOTIFY themeChanged)
  Q_PROPERTY(QColor danger READ danger NOTIFY themeChanged)

public:
  explicit ThemeManager(QObject *parent = nullptr) : QObject(parent) {
    registerBuiltinThemes();
    loadUserThemes();

    QSettings settings("phos", "phos");
    const QString saved = settings.value("theme", "Monochrome").toString();
    current_theme_ =
        themes_.contains(saved) ? saved : QStringLiteral("Monochrome");
    editor_font_size_ =
        qBound(12, settings.value("editorFontSize", 16).toInt(), 28);
    vim_mode_ = settings.value("vimMode", false).toBool();
  }

  QString currentTheme() const { return current_theme_; }
  QStringList availableThemes() const { return theme_order_; }
  int editorFontSize() const { return editor_font_size_; }
  bool vimMode() const { return vim_mode_; }

  void setVimMode(bool enabled) {
    if (enabled == vim_mode_)
      return;
    vim_mode_ = enabled;
    QSettings settings("phos", "phos");
    settings.setValue("vimMode", vim_mode_);
    emit vimModeChanged();
  }

  void setEditorFontSize(int size) {
    const int clamped = qBound(12, size, 28);
    if (clamped == editor_font_size_)
      return;
    editor_font_size_ = clamped;
    QSettings settings("phos", "phos");
    settings.setValue("editorFontSize", editor_font_size_);
    emit editorFontSizeChanged();
  }

  void setCurrentTheme(const QString &name) {
    if (name == current_theme_ || !themes_.contains(name))
      return;
    current_theme_ = name;
    QSettings settings("phos", "phos");
    settings.setValue("theme", current_theme_);
    emit themeChanged();
  }

  Q_INVOKABLE void nextTheme() {
    if (theme_order_.isEmpty())
      return;
    const int idx = theme_order_.indexOf(current_theme_);
    const int nextIdx = (idx + 1) % theme_order_.size();
    setCurrentTheme(theme_order_.at(nextIdx));
  }

  Q_INVOKABLE void reloadCustomThemes() {
    const QString previous = current_theme_;
    theme_order_.clear();
    themes_.clear();
    registerBuiltinThemes();
    loadUserThemes();
    if (!themes_.contains(current_theme_))
      current_theme_ = QStringLiteral("Monochrome");
    emit themesChanged();
    if (previous != current_theme_)
      emit themeChanged();
  }

  Q_INVOKABLE QVariantMap themePreview(const QString &name) const {
    const ThemeColors &c = colorsFor(name);
    return {
        {"background", c.background},
        {"surface", c.surface},
        {"text", c.text},
        {"accent", c.accent},
    };
  }

  QColor background() const { return active().background; }
  QColor surface() const { return active().surface; }
  QColor surfaceHover() const { return active().surfaceHover; }
  QColor surfaceActive() const { return active().surfaceActive; }
  QColor border() const { return active().border; }
  QColor text() const { return active().text; }
  QColor textMuted() const { return active().textMuted; }
  QColor textDim() const { return active().textDim; }
  QColor accent() const { return active().accent; }
  QColor selection() const { return active().selection; }
  QColor selectionText() const { return active().selectionText; }
  QColor danger() const { return active().danger; }

signals:
  void themeChanged();
  void themesChanged();
  void editorFontSizeChanged();
  void vimModeChanged();

private:
  QString current_theme_;
  int editor_font_size_ = 16;
  bool vim_mode_ = false;
  QStringList theme_order_;
  QMap<QString, ThemeColors> themes_;

  const ThemeColors &active() const { return colorsFor(current_theme_); }

  const ThemeColors &colorsFor(const QString &name) const {
    auto it = themes_.constFind(name);
    if (it != themes_.constEnd())
      return it.value();
    return themes_.constBegin().value();
  }

  void addTheme(const QString &name, const ThemeColors &colors) {
    if (!themes_.contains(name))
      theme_order_.append(name);
    themes_.insert(name, colors);
  }

  void registerBuiltinThemes() {
    addTheme("Monochrome", {
                               QColor("#141414"), // background
                               QColor("#1c1c1e"), // surface
                               QColor("#262629"), // surfaceHover
                               QColor("#2c2c2e"), // surfaceActive
                               QColor("#2c2c2e"), // border
                               QColor("#f2f2f7"), // text
                               QColor("#98989d"), // textMuted
                               QColor("#636366"), // textDim
                               QColor("#e5e5ea"), // accent
                               QColor("#3a3a3c"), // selection
                               QColor("#ffffff"), // selectionText
                               QColor("#ff453a"), // danger
                           });

    addTheme("Catppuccin Mocha", {
                                     QColor("#1e1e2e"),
                                     QColor("#181825"),
                                     QColor("#313244"),
                                     QColor("#45475a"),
                                     QColor("#313244"),
                                     QColor("#cdd6f4"),
                                     QColor("#a6adc8"),
                                     QColor("#6c7086"),
                                     QColor("#cba6f7"),
                                     QColor("#45475a"),
                                     QColor("#cdd6f4"),
                                     QColor("#f38ba8"),
                                 });

    addTheme("Tokyo Night", {
                                QColor("#1a1b26"),
                                QColor("#16161e"),
                                QColor("#24283b"),
                                QColor("#292e42"),
                                QColor("#292e42"),
                                QColor("#c0caf5"),
                                QColor("#9aa5ce"),
                                QColor("#565f89"),
                                QColor("#7aa2f7"),
                                QColor("#33467c"),
                                QColor("#c0caf5"),
                                QColor("#f7768e"),
                            });

    addTheme("Nord", {
                         QColor("#2e3440"),
                         QColor("#272c36"),
                         QColor("#3b4252"),
                         QColor("#434c5e"),
                         QColor("#3b4252"),
                         QColor("#eceff4"),
                         QColor("#d8dee9"),
                         QColor("#616e88"),
                         QColor("#88c0d0"),
                         QColor("#4c566a"),
                         QColor("#eceff4"),
                         QColor("#bf616a"),
                     });

    addTheme("Rosé Pine", {
                              QColor("#191724"),
                              QColor("#1f1d2e"),
                              QColor("#26233a"),
                              QColor("#2a273f"),
                              QColor("#26233a"),
                              QColor("#e0def4"),
                              QColor("#908caa"),
                              QColor("#6e6a86"),
                              QColor("#c4a7e7"),
                              QColor("#403d52"),
                              QColor("#e0def4"),
                              QColor("#eb6f92"),
                          });

    addTheme("Gruvbox Dark", {
                                 QColor("#1d2021"),
                                 QColor("#282828"),
                                 QColor("#32302f"),
                                 QColor("#3c3836"),
                                 QColor("#3c3836"),
                                 QColor("#ebdbb2"),
                                 QColor("#bdae93"),
                                 QColor("#7c6f64"),
                                 QColor("#d3869b"),
                                 QColor("#504945"),
                                 QColor("#fbf1c7"),
                                 QColor("#fb4934"),
                             });

    addTheme("Catppuccin Latte", {
                                     QColor("#eff1f5"),
                                     QColor("#e6e9ef"),
                                     QColor("#dce0e8"),
                                     QColor("#ccd0da"),
                                     QColor("#bcc0cc"),
                                     QColor("#4c4f69"),
                                     QColor("#6c6f85"),
                                     QColor("#9ca0b0"),
                                     QColor("#8839ef"),
                                     QColor("#acb0be"),
                                     QColor("#4c4f69"),
                                     QColor("#d20f39"),
                                 });
  }

  void loadUserThemes() {
    const QString configDir =
        QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    if (configDir.isEmpty())
      return;

    const QDir dir(configDir + "/themes");
    if (!dir.exists())
      return;

    const QStringList files =
        dir.entryList({"*.json"}, QDir::Files | QDir::Readable, QDir::Name);
    for (const QString &fileName : files) {
      QFile file(dir.filePath(fileName));
      if (!file.open(QIODevice::ReadOnly))
        continue;

      const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
      if (!doc.isObject())
        continue;

      const QJsonObject obj = doc.object();
      const QString name =
          obj.value("name").toString(fileName.chopped(5)).trimmed();
      if (name.isEmpty())
        continue;

      const ThemeColors fallback = colorsFor("Monochrome");
      auto readColor = [&](const char *key, const QColor &def) {
        const QString val = obj.value(key).toString();
        const QColor c(val);
        return c.isValid() ? c : def;
      };

      addTheme(name, {
                         readColor("background", fallback.background),
                         readColor("surface", fallback.surface),
                         readColor("surfaceHover", fallback.surfaceHover),
                         readColor("surfaceActive", fallback.surfaceActive),
                         readColor("border", fallback.border),
                         readColor("text", fallback.text),
                         readColor("textMuted", fallback.textMuted),
                         readColor("textDim", fallback.textDim),
                         readColor("accent", fallback.accent),
                         readColor("selection", fallback.selection),
                         readColor("selectionText", fallback.selectionText),
                         readColor("danger", fallback.danger),
                     });
    }
  }
};
