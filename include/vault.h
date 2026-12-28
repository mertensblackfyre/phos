#pragma once

#include <QAbstractItemModel>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFileSystemModel>
#include <QObject>
#include <QSaveFile>
#include <QVariant>
#include <QtQml/qqmlregistration.h>

class Vault : public QObject {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(QAbstractItemModel *model READ model CONSTANT)
  Q_PROPERTY(QModelIndex rootIndex READ rootIndex CONSTANT)
  Q_PROPERTY(QString vaultName READ vaultName CONSTANT)
  Q_PROPERTY(QString vaultPath READ vaultPath CONSTANT)

public:
  explicit Vault(QObject *parent = nullptr) : QObject(parent) {
    const QString root = QDir::home().filePath("phos-notes");
    QDir().mkpath(root);

    model_.setFilter(QDir::AllDirs | QDir::Files | QDir::NoDotAndDotDot);
    model_.setNameFilters({"*.md"});
    model_.setNameFilterDisables(false);
    root_index_ = model_.setRootPath(root);
  }

  QAbstractItemModel *model() { return &model_; }
  QModelIndex rootIndex() const { return root_index_; }
  QString vaultName() const { return QFileInfo(model_.rootPath()).fileName(); }
  QString vaultPath() const { return model_.rootPath(); }

  Q_INVOKABLE bool isDir(const QString &path) const {
    return QFileInfo(path).isDir();
  }

  Q_INVOKABLE QVariant read(const QString &path) const {
    if (!QFileInfo(path).isFile())
      return {};
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
      return {}; // undefined in QML
    return QString::fromUtf8(file.readAll());
  }

  Q_INVOKABLE bool write(const QString &path, const QString &text) const {
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly))
      return false;
    const QByteArray bytes = text.toUtf8();
    if (file.write(bytes) != bytes.size()) {
      file.cancelWriting();
      return false;
    }
    return file.commit();
  }

  Q_INVOKABLE QString createNote(const QString &parentPath = QString()) const {
    const QString path = freePath("Untitled", ".md", parentPath);
    QFile file(path);
    return file.open(QIODevice::WriteOnly | QIODevice::NewOnly) ? path
                                                                : QString();
  }

  Q_INVOKABLE bool createFolder(const QString &parentPath = QString()) const {
    return QDir().mkdir(freePath("New folder", "", parentPath));
  }

  Q_INVOKABLE bool rename(const QString &path, const QString &newName) const {
    const QString trimmed = newName.trimmed();
    if (trimmed.isEmpty() || trimmed == "." || trimmed == ".." ||
        trimmed.contains('/') || trimmed.contains('\\'))
      return false;

    const QFileInfo info(path);
    QString name = trimmed;
    if (info.isFile() && !name.endsWith(".md"))
      name += ".md";

    const QString target = info.dir().filePath(name);
    if (target == path)
      return true;
    return !QFileInfo::exists(target) && QDir().rename(path, target);
  }

  Q_INVOKABLE bool trash(const QString &path) const {
    return QFile::moveToTrash(path);
  }

private:
  QFileSystemModel model_;
  QPersistentModelIndex root_index_;

  QDir resolveDir(const QString &parentPath) const {
    if (parentPath.isEmpty())
      return QDir(model_.rootPath());
    const QFileInfo info(parentPath);
    if (info.isDir())
      return QDir(parentPath);
    if (info.exists())
      return info.dir();
    return QDir(model_.rootPath());
  }

  QString freePath(const QString &name, const QString &extension,
                   const QString &parentPath = QString()) const {
    const QDir dir = resolveDir(parentPath);
    QString path = dir.filePath(name + extension);
    for (int i = 1; QFileInfo::exists(path); ++i)
      path = dir.filePath(QString("%1 %2%3").arg(name).arg(i).arg(extension));
    return path;
  }
};
