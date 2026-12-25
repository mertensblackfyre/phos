

#include "../utils/log.h"
#include <QMainWindow>
#include <QTextEdit>

class Window : public QMainWindow {
public:
  Window() {
    setWindowTitle("phos");
    setCentralWidget(new QTextEdit(this));
    resize(900, 600);

    PHOS_LOG(logalter::LogLevel::INFO, "works {}", "phos");
  }
};
