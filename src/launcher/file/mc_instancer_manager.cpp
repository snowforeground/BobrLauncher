#include "file/mc_instancer_manager.h"
#include "file/file_provider.h"
#include <filesystem>
#include <iostream>

mc_instancer_manager::mc_instancer_manager() {}

mc_instancer_manager::~mc_instancer_manager() {}

void mc_instancer_manager::scan() {
  for (std::filesystem::path &p : file_provider::scan_instances()) {
    // TODO: Need toml config check
    instances.push_back({p, "", "", ""});
  }
}

void mc_instancer_manager::call(std::string name) {}
