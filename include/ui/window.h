#include "../core/log.h"
#include "../core/vault.h"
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
    Vault a;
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

    const QFileInfoList notes = a.list_notes("~/phos-notes");
    for (const QFileInfo &info : notes) {
      auto *item = new QListWidgetItem(info.completeBaseName(), list_view);
      item->setData(Qt::UserRole, info.absoluteFilePath());
    }

    PHOS_LOG(logalter::LogLevel::INFO, "works {}", "phos");
  }
};
