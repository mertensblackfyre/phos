#include "../include/ui/window.h"
#include "../include/utils/common.h"
#include <QApplication>

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  Window window;
  window.show();

  return app.exec();

  Common::create_value("~/phos-notes");

  return app.exec();
}
