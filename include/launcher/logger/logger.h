#ifndef LOGGER_H
#define LOGGER_H

#include <fstream>
#include <mutex>
#include <string>
enum class log_types { INFO, WARN, ERR, FATAL };

class logger {
public:
  logger();

  ~logger();

  void info(std::string &str);

  void info(const char *str);

  void log(std::string &str, log_types type);

  void log(const char *str, log_types type);

private:
  std::fstream file;

  std::string filename;

  std::mutex mtx;

  void open();

  void close();

  bool is_valid() const;

  std::string get_formated_time();
};

#endif
