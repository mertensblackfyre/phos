#pragma once

#include "logger.hpp"
#include "logger_console.hpp"
#include "logger_file.hpp"

#include <fmt/format.h>

#include <string>
#include <string_view>
#include <utility>

namespace phos::log {

inline logalter::LoggerConsole &console_sink() {
  static logalter::LoggerConsole instance;
  return instance;
}

inline logalter::LoggerFile &file_sink() {
  static logalter::LoggerFile instance{"phos.log", "a"};
  return instance;
}

inline const char *short_path(const char *path) {
  const std::string_view sv(path);

  for (std::string_view marker : {"src/", "include/"}) {
    const auto pos = sv.rfind(marker);
    if (pos != std::string_view::npos && (pos == 0 || sv[pos - 1] == '/')) {
      return path + pos;
    }
  }

  const auto slash = sv.find_last_of("/\\");
  return slash == std::string_view::npos ? path : path + slash + 1;
}

template <typename... Args>
void write(logalter::LogLevel level, bool to_file, const char *file, int line,
           fmt::format_string<Args...> format, Args &&...args) {
  const std::string msg = fmt::format(format, std::forward<Args>(args)...);
  const char *where = short_path(file);

  console_sink().log(msg, level, where, line);
  if (to_file) {
    file_sink().log(msg, level, where, line);
  }
}

} // namespace phos::log

#define PHOS_LOG(level, ...)                                                   \
  ::phos::log::write((level), false, __FILE__, __LINE__, __VA_ARGS__)

#define PHOS_LOG_FILE(level, ...)                                              \
  ::phos::log::write((level), true, __FILE__, __LINE__, __VA_ARGS__)
