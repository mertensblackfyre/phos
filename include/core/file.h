

#pragma once

#include "log.h"
#include <QSaveFile>
#include <QTextEdit>
#include <cstdlib>
#include <qtextedit.h>
#include <qwidget.h>

class File {

public:
  static int save_file(const std::string &path, QWidget *editor) {

    QTextEdit *e = static_cast<QTextEdit *>(editor);
    QSaveFile *s = new QSaveFile(path, editor);

    if (!s->open(QIODevice::WriteOnly)) {
      PHOS_LOG(logalter::LogLevel::ERROR, "error: saving file {}",
               s->errorString().toStdString());
      return EXIT_FAILURE;
    }

    s->write(e->toPlainText().toUtf8());
    if (s->commit()) {
      PHOS_LOG(logalter::LogLevel::INFO, "{} saved", path);
      return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
  };

private:
};
