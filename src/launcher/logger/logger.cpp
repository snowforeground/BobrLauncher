#include "logger/logger.h"
#include "file/file_provider.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <ios>
#include <iostream>
#include <mutex>
#include <sstream>

logger::logger() {
  filename = "logs.log";
  open();
}

logger::~logger() { close(); }

void logger::info(std::string &str) { log(str.c_str(), log_types::INFO); }

void logger::info(const char *str) { log(str, log_types::INFO); }

void logger::log(std::string &str, log_types type) { log(str.c_str(), type); }

void logger::log(const char *str, log_types type) {
  std::lock_guard<std::mutex> lock(mtx);
  std::string msg =
      get_formated_time() + '<' + "file:line" + "> (type): " + str;
  std::cout << msg << std::endl;
  file << msg << std::endl;
}

void logger::open() {
  file.open(file_provider::get_logger_path(filename),
            std::ios::in | std::ios::out);
}

void logger::close() { file.close(); }

bool logger::is_valid() const { return file && file.is_open(); }

std::string logger::get_formated_time() {
  auto time = std::chrono::system_clock::now();
  std::time_t now_c = std::chrono::system_clock::to_time_t(time);
  std::tm loc_tm{};
#if defined(_WIN32)
  // localtime_s()
#else
  localtime_r(&now_c, &loc_tm);
#endif
  std::ostringstream ss;
  ss << '[' << std::put_time(&loc_tm, "%Y-%m-%d %H:%M:%S") << "] ";
  return ss.str();
}
