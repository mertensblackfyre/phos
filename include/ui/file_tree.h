#pragma once

#include <QDir>
#include <QFileInfo>
#include <QFileSystemModel>
#include <QTreeView>

class FileTree : public QTreeView {
  Q_OBJECT

public:
  explicit FileTree(const QString &root, QWidget *parent = nullptr)
      : QTreeView(parent), model_(new QFileSystemModel(this)) {
    QDir().mkpath(root);

    model_->setFilter(QDir::AllDirs | QDir::Files | QDir::NoDotAndDotDot);
    model_->setNameFilters({"*.md"});
    model_->setNameFilterDisables(false);

    setModel(model_);
    setRootIndex(model_->setRootPath(root));

    for (int column = 1; column < model_->columnCount(); ++column) {
      hideColumn(column);
    }
    setHeaderHidden(true);
    setAnimated(true);

    connect(selectionModel(), &QItemSelectionModel::currentChanged, this,
            [this](const QModelIndex &current) {
              if (current.isValid() && !model_->isDir(current)) {
                emit file_selected(model_->filePath(current));
              }
            });
  }

signals:
  void file_selected(const QString &path);

private:
  QFileSystemModel *model_;
};
