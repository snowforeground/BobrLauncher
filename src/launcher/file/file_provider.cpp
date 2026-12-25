#include "file/file_provider.h"

#include <filesystem>
#include <stdexcept>
#include <vector>

#define PATH std::filesystem::path
#define FS std::filesystem

std::vector<std::filesystem::path> file_provider::scan_instances() {
  PATH cur = FS::weakly_canonical(FS::current_path() / "inst");

  if (!FS::exists(cur) || !FS::is_directory(cur)) {
    throw std::runtime_error("Cannot scan candidates with not existed dir!");
  }

  std::vector<std::filesystem::path> pathes{};

  for (const auto &i : FS::directory_iterator(cur)) {
    if (i.is_directory()) {
      pathes.push_back(i);
    }
  }

  return pathes;
}

std::string file_provider::get_current_path() {
  return FS::weakly_canonical(FS::current_path()).generic_string();
}

std::string file_provider::get_logger_path(std::string &filename) {
  return FS::weakly_canonical(FS::current_path() / "logs" / filename)
      .generic_string();
}
