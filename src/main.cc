#include "../include/ui/window.h"
#include <QApplication>
#include <qcoreevent.h>

#include <QDebug>
#include <QFile>
int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  app.setStyle("Fusion");

  QFile style(":/styles/dark.qss");
  if (style.open(QIODevice::ReadOnly)) {
    app.setStyleSheet(QString::fromUtf8(style.readAll()));
  } else {
    qWarning() << "Could not load stylesheet:" << style.errorString();
  }

  Window window;
  window.show();

  return app.exec();
}
