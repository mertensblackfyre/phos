#include "../core/log.h"
#include "../core/vault.h"
#include "filetree.h"
#include <QMainWindow>
#include <QTextEdit>

#include <QListView>
#include <QListWidget>
#include <QSplitter>
#include <qfileinfo.h>
#include <qlistwidget.h>
#include <qtextedit.h>

class Window : public QMainWindow {
public:
  Window() {
    setWindowTitle("phos");
    resize(900, 600);

    QTextEdit *editor = new QTextEdit(this);

    QSplitter *splitter = new QSplitter();
    QListWidget *list_view = new QListWidget;
    splitter->addWidget(list_view);

    splitter->addWidget(list_view);
    splitter->addWidget(editor);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({220, 680});

    setCentralWidget(splitter);
    const auto root = QString::fromStdString(Vault::home_path("~/phos-notes"));
    splitter->insertWidget(0, new FileTree(root, splitter));
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);

    PHOS_LOG(logalter::LogLevel::INFO, "works {}", "phos");
  }
};
