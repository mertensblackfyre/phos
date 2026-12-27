#pragma once

#include "core/file.h"
#include "core/log.h"

#include <QDateTime>
#include <QFile>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QShortcut>
#include <QTextEdit>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

class CenteredEditor : public QTextEdit {
public:
  using QTextEdit::QTextEdit;

protected:
  void resizeEvent(QResizeEvent *event) override {
    const int side = std::max(0, (width() - 760) / 2);
    setViewportMargins(side, 0, side, 0);
    QTextEdit::resizeEvent(event);
  }
};

class EditorTab : public QWidget {
public:
  explicit EditorTab(const QString &file_path, QWidget *parent = nullptr)
      : QWidget(parent), current_path_(file_path),
        editor_(new CenteredEditor(this)) {

    info_label_ = new QLabel(this);
    info_label_->setObjectName("fileInfo");
    info_label_->setTextFormat(Qt::PlainText);
    info_label_->setMaximumWidth(760);

    auto *header = new QHBoxLayout;
    header->addStretch(1);
    header->addWidget(info_label_, 100);
    header->addStretch(1);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addLayout(header);
    layout->addWidget(editor_);
    update_info();

    load();

    save_timer_.setSingleShot(true);
    save_timer_.setInterval(1000);
    connect(&save_timer_, &QTimer::timeout, this, [this] { save(); });

    connect(editor_, &QTextEdit::textChanged, this,
            [this] { save_timer_.start(); });

    auto *shortcut = new QShortcut(QKeySequence::Save, this);
    shortcut->setContext(Qt::WidgetWithChildrenShortcut);
    connect(shortcut, &QShortcut::activated, this, [this] { save(); });
  }

  void save() {
    save_timer_.stop();
    if (!loaded_ || !editor_->document()->isModified()) {
      return;
    }
    File::save_file(current_path_.toStdString(), editor_);
  }

  const QString &path() const { return current_path_; }

private:
  void update_info() {
    const QFileInfo info(current_path_);
    const QString format = "d MMM yyyy, h:mm AP";
    const QDateTime created = info.birthTime();

    info_label_->setText(
        QString("%1\nCreated: %2  ·  Modified: %3")
            .arg(info.fileName(),
                 created.isValid() ? created.toString(format) : "unknown",
                 info.lastModified().toString(format)));
  }
  void load() {
    QFile file(current_path_);
    if (!file.open(QIODevice::ReadOnly)) {
      PHOS_LOG(logalter::LogLevel::ERROR, "Could not open {}",
               current_path_.toStdString());
      editor_->setReadOnly(true);
      return;
    }

    editor_->setMarkdown(QString::fromUtf8(file.readAll()));
    editor_->document()->setModified(false);
    loaded_ = true;
  }

  QString current_path_;
  QTextEdit *editor_;
  QTimer save_timer_;
  QLabel *info_label_ = nullptr;
  bool loaded_ = false;
};
