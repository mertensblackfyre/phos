#include "../include/ui/window.h"
#include "core/log.h"
#include <QApplication>
#include <logger.hpp>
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
    PHOS_LOG(logalter::LogLevel::WARNING, "Could not load stylesheet: {}",
             style.errorString().toStdString());
  }

  Window window;
  window.show();

  return app.exec();
}
