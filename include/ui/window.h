#include "../core/log.h"
#include "../core/vault.h"
#include "filetree.h"
#include <QMainWindow>
#include <QTextEdit>

#include <QCloseEvent>
#include <QListView>
#include <QListWidget>
#include <QSplitter>
#include <fmt/color.h>
#include <qcoreevent.h>
#include <qfileinfo.h>
#include <qlistwidget.h>
#include <qtextedit.h>
#include <qwidget.h>

class Window : public QMainWindow {
public:
  Window() {
    setWindowTitle("phos");
    resize(900, 600);

    QTextEdit *editor = new QTextEdit(this);

    QSplitter *splitter = new QSplitter();

    splitter->addWidget(editor);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({220, 680});

    setCentralWidget(splitter);
    const auto root = QString::fromStdString(Vault::home_path("~/phos-notes"));

    tree_ = new FileTree(root, splitter, editor);
    splitter->insertWidget(0, tree_);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);

    PHOS_LOG(logalter::LogLevel::INFO, "works {}", "phos");
  }

private:
  std::string current_path_;
  FileTree *tree_ = nullptr;

protected:
  void closeEvent(QCloseEvent *event) override { tree_->save_current(); }
};
