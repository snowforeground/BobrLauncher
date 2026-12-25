#ifndef MC_EXECUTOR_H
#define MC_EXECUTOR_H

#include "file/mc_instancer_manager.h"

#include "boost/process/v1.hpp"
#include "nlohmann/json.hpp"
#include <fstream>
#include <iostream>

namespace bp = boost::process::v1;
namespace fs = std::filesystem;
using json = nlohmann::json;

bool is_library_allowed_on_linux(const json &lib);

std::vector<std::string> build_launch_args(const fs::path &mc_dir,
                                           const std::string &version_id,
                                           const std::string &username);

class mc_executor {
public:
  static void run(INSTANCE &inst);
};

#endif
