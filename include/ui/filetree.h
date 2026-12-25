#pragma once

#include <QDir>
#include <QFileSystemModel>
#include <QMessageBox>
#include <QTextEdit>
#include <QTreeView>
#include <qfiledevice.h>
#include <qwidget.h>

class FileTree : public QTreeView {
public:
  explicit FileTree(const QString &root, QWidget *parent = nullptr,
                    QTextEdit *editor = nullptr)
      : QTreeView(parent), model_(new QFileSystemModel(this)) {
    QDir().mkpath(root);

    model_->setFilter(QDir::AllDirs | QDir::Files | QDir::NoDotAndDotDot);
    model_->setNameFilters({"*.md"});
    model_->setNameFilterDisables(false);

    setModel(model_);
    setRootIndex(model_->setRootPath(root));

    connect(selectionModel(), &QItemSelectionModel::currentChanged, this,
            [this, editor](const QModelIndex &current, const QModelIndex &) {
              if (current.isValid()) {
                const QString file_path = model_->filePath(current);
                const QFileInfo info(file_path);
                if (!info.isFile()) {
                  return;
                }
                QFile file(file_path);
                if (!file.open(QIODevice::ReadWrite)) {
                  QMessageBox::information(0, "info", file.errorString());
                  return;
                }
                QTextStream in(&file);
                in.setEncoding(QStringConverter::Utf8);
                (editor)->setPlainText(in.readAll());
              }
            });

    for (int column = 1; column < model_->columnCount(); ++column) {
      hideColumn(column);
    }
    setHeaderHidden(true);
  }

private:
  QFileSystemModel *model_;
};
