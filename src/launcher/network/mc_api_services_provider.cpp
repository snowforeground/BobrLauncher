#include "network/mc_api_services_provider.h"
#include "cpr/cpr.h"
#include "file/file_provider.h"
#include "nlohmann/json.hpp"
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>

bool mc_api_services_provider::download_version_manifest() {
  std::filesystem::path _p = std::filesystem::weakly_canonical(
      std::filesystem::current_path() / "assets" / "manifest");

  std::filesystem::create_directories(_p);
  std::fstream file(_p, std::ios::out | std::ios::in);
  auto manifest_res = cpr::Get(cpr::Url{
      "https://piston-meta.mojang.com/mc/game/version_manifest_v2.json"});
  file << manifest_res.text;
  file.close();

  std::fstream ver_file(file_provider::get_current_path() + "1.20.1.json",
                        std::ios::out | std::ios::in);
  auto ver_res = cpr::Get(
      cpr::Url{"https://piston-meta.mojang.com/v1/packages/"
               "7d22ec1fc932b4fcd0606ad7d076e47c31bb98c9/1.20.1.json"});
  ver_file << ver_res.text;
  ver_file.close();

  std::cout << ver_res.text << std::endl;

  return true;
}
