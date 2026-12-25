#ifndef FILE_PROVIDER_H
#define FILE_PROVIDER_H

#include <filesystem>
#include <string>
#include <vector>
class file_provider {
public:
  static std::vector<std::filesystem::path> scan_instances();

  static std::string get_current_path();

  static std::string get_logger_path(std::string &filename);
};

#endif
