#pragma once

#include "core/file.h"
#include "core/log.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFileSystemModel>
#include <QShortcut>
#include <QTextEdit>
#include <QTextStream>
#include <QTimer>
#include <QTreeView>

class FileTree : public QTreeView {
public:
  explicit FileTree(const QString &root, QWidget *parent = nullptr,
                    QTextEdit *editor = nullptr)
      : QTreeView(parent), model_(new QFileSystemModel(this)) {
    QDir().mkpath(root);

    if (editor == nullptr) {
      return;
    }
    editor_ = editor;

    // Model and view
    model_->setFilter(QDir::AllDirs | QDir::Files | QDir::NoDotAndDotDot);
    model_->setNameFilters({"*.md"});
    model_->setNameFilterDisables(false);

    setModel(model_);
    setRootIndex(model_->setRootPath(root));

    // Save before switching
    connect(selectionModel(), &QItemSelectionModel::currentChanged, this,
            [this, editor]() {
              if (editor->document()->isModified()) {
                File::save_file(current_path_.toStdString(), editor);
                return;
              }
            });

    // Open the selected file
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
                (editor)->setMarkdown(in.readAll());
                save_timer_.stop();
              }
            });

    // Autosave
    save_timer_.setSingleShot(true);
    save_timer_.setInterval(1000);
    connect(&save_timer_, &QTimer::timeout, this, [this] { save_current(); });
    connect(editor_, &QTextEdit::textChanged, this,
            [this] { save_timer_.start(); });

    // Save shortcut
    QShortcut *shortcut = new QShortcut(QKeySequence::Save, editor);
    connect(shortcut, &QShortcut::activated, this, [this, editor] {
      File::save_file(current_path_.toStdString(), editor);
    });

    // Columns and header
    for (int column = 1; column < model_->columnCount(); ++column) {
      hideColumn(column);
    }
    setHeaderHidden(true);
  }

  void save_current() {
    if (!current_path_.isEmpty()) {
      File::save_file(current_path_.toStdString(), editor_);
    }
  }

private:
  QFileSystemModel *model_;
  QString current_path_;
  QTextEdit *editor_;
  QTimer save_timer_;
};
