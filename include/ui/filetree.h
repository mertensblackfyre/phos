#pragma once

#include <QDir>
#include <QFileSystemModel>
#include <QTreeView>

class FileTree : public QTreeView {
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
  }

private:
  QFileSystemModel *model_;
};
