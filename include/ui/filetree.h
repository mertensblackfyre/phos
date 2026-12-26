#pragma once

#include "core/log.h"
#include <QDir>
#include <QFileSystemModel>
#include <QMessageBox>
#include <QSaveFile>
#include <QShortcut>
#include <QTextEdit>
#include <QTreeView>
#include <logger.hpp>
#include <qevent.h>
#include <qfiledevice.h>
#include <qnamespace.h>
#include <qobjectdefs.h>
#include <qshortcut.h>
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
              if (editor == nullptr) {
                PHOS_LOG(logalter::LogLevel::ERROR, "QTextEdit is null");
                return;
              }

              if (current.isValid()) {
                const QString file_path = model_->filePath(current);
                const QFileInfo info(file_path);

                if (!info.isFile()) {

                  return;
                }
                QFile file(file_path);
                if (!file.open(QIODevice::ReadOnly)) {
                  return;
                }
                current_path_ = file_path;
                QTextStream in(&file);
                in.setEncoding(QStringConverter::Utf8);
                (editor)->setPlainText(in.readAll());
              }
            });

    // Saving file
    QShortcut *shortcut = new QShortcut(QKeySequence::Save, editor);
    connect(shortcut, &QShortcut::activated, this, [this, editor] {
      QSaveFile *s = new QSaveFile(current_path_, editor);
      if (!s->open(QIODevice::WriteOnly)) {
        PHOS_LOG(logalter::LogLevel::ERROR, "error: saving file {}",
                 s->errorString().toStdString());
        return;
      }

      s->write(editor->toPlainText().toUtf8());
      if (s->commit()) {
        PHOS_LOG(logalter::LogLevel::INFO, "saved");
        return;
      }
    });
    for (int column = 1; column < model_->columnCount(); ++column) {
      hideColumn(column);
    }
    setHeaderHidden(true);
  }

private:
  QFileSystemModel *model_;
  QString current_path_;
};
