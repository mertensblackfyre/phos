#pragma once

#include "log.h"
#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fmt/color.h>
#include <logger.hpp>
#include <qdir.h>
#include <string>

class Vault {

public:
  QFileInfoList list_notes(const std::string &path) {
    QDirIterator it(QString::fromStdString(home_path(path)), {"*.md"},
                    QDir::Files | QDir::NoSymLinks,
                    QDirIterator::Subdirectories);
    QFileInfoList notes;
    while (it.hasNext())
      notes.append(it.nextFileInfo());

    std::sort(notes.begin(), notes.end(),
              [](const QFileInfo &a, const QFileInfo &b) {
                return a.lastModified() > b.lastModified();
              });
    return notes;
  }
  static void create_value(const std::string &path) {
    if (!std::filesystem::exists(path)) {
      PHOS_LOG(logalter::LogLevel::WARNING, "{} does not exist. creating {}",
               path, path);

      int ec = create_dir(home_path(path));
      if (ec == EXIT_SUCCESS) {
        PHOS_LOG(logalter::LogLevel::INFO, "vault created in {}", path);
        return;
      }
    }
    return;
  };

private:
  static std::string home_path(const std::string &path) {
    if (path.rfind("~/", 0) == 0) {
      const char *home = std::getenv("HOME");
      if (!home) {
        return path;
      }

      std::filesystem::path full_path =
          std::filesystem::path(home) / path.substr(2);
      return full_path.string();
    }
    return path;
  }
  static int create_dir(const std::string &path) {
    std::error_code ec;
    std::filesystem::create_directories(path, ec);
    if (ec) {
      PHOS_LOG(logalter::LogLevel::ERROR, "error creating dir: {} ({})", path,
               ec.message());

      return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
  }
};
