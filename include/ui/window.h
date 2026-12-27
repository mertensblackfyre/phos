#include "../core/log.h"
#include "../core/vault.h"
#include "editor_tab.h"
#include "file_tree.h"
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

    QSplitter *splitter = new QSplitter();
    splitter->setContentsMargins(8, 8, 8, 8);
    splitter->setHandleWidth(8);

    tabs_ = new QTabWidget;
    tabs_->setTabsClosable(true);
    tabs_->setMovable(true);
    splitter->addWidget(tabs_);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({220, 680});
    connect(tabs_, &QTabWidget::tabCloseRequested, this,
            [this](int index) { close_tab(index); });

    setCentralWidget(splitter);
    const auto root = QString::fromStdString(Vault::home_path("~/phos-notes"));

    tree_ = new FileTree(root, splitter);
    connect(tree_, &FileTree::file_selected, this, &Window::open_file);

    splitter->insertWidget(0, tree_);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);

    PHOS_LOG(logalter::LogLevel::INFO, "works {}", "phos");
  }

private:
  void open_file(const QString &path) {
    constexpr int max_tabs = 5;
    if (tabs_->count() >= max_tabs) {
      close_tab(0);
    }
    for (int i = 0; i < tabs_->count(); ++i) {
      auto *tab = static_cast<EditorTab *>(tabs_->widget(i));
      if (tab->path() == path) {
        tabs_->setCurrentIndex(i);
        return;
      }
    }

    auto *tab = new EditorTab(path);
    const QString name = QFileInfo(path).completeBaseName();
    const QString title = name.size() > 15 ? name.left(15) + "..." : name;

    const int index = tabs_->addTab(tab, title);
    tabs_->setTabToolTip(index, name);
    tabs_->setCurrentIndex(index);
  }

  void close_tab(int index) {
    auto *tab = static_cast<EditorTab *>(tabs_->widget(index));
    tab->save();
    tabs_->removeTab(index);
    tab->deleteLater();
  }

  FileTree *tree_ = nullptr;
  QTabWidget *tabs_ = nullptr;

protected:
  void closeEvent(QCloseEvent *event) override {
    for (int i = 0; i < tabs_->count(); ++i)
      static_cast<EditorTab *>(tabs_->widget(i))->save();
  }
};
