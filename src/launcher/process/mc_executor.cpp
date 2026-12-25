#include "process/mc_executor.h"
#include <iostream>

namespace fs = std::filesystem;
using json = nlohmann::json;

bool is_library_allowed_on_linux(const json &lib) {
  // 1. Отсеиваем нативные пакеты под чужую архитектуру процессора
  std::string name = lib.value("name", "");
#if defined(__x86_64__) || defined(_M_X64)
  if (name.find("aarch_64") != std::string::npos ||
      name.find("arm64") != std::string::npos) {
    return false;
  }
#elif defined(__aarch64__)
  if (name.find("x86_64") != std::string::npos) {
    return false;
  }
#endif

  // 2. Проверяем стандартные правила ОС из JSON
  if (!lib.contains("rules")) {
    return true;
  }

  bool allowed = false;
  for (const auto &rule : lib["rules"]) {
    std::string action = rule.value("action", "allow");
    bool os_matches = true;

    if (rule.contains("os")) {
      std::string os_name = rule["os"].value("name", "");
      os_matches = (os_name == "linux");
    }

    if (os_matches) {
      allowed = (action == "allow");
    }
  }
  return allowed;
}

std::vector<std::string> build_launch_args(const fs::path &mc_dir,
                                           const std::string &version_id,
                                           const std::string &username) {
  auto java_path = bp::search_path("java");
  std::cout << "Java path: '" << java_path.string() << "'\n";

  fs::path version_dir = mc_dir / "versions" / version_id;
  fs::path json_path = version_dir / (version_id + ".json");
  fs::path client_jar = version_dir / (version_id + ".jar");
  fs::path natives_dir = version_dir / "natives";
  fs::path assets_dir = mc_dir / "assets";

  fs::create_directories(natives_dir);

  std::ifstream f(json_path);
  json ver_json = json::parse(f);

  std::string classpath;
  const char sep = ':';

  for (const auto &lib : ver_json["libraries"]) {
    if (!is_library_allowed_on_linux(lib)) {
      continue;
    }

    if (lib.contains("downloads") && lib["downloads"].contains("artifact")) {
      std::string rel_path = lib["downloads"]["artifact"]["path"];
      fs::path full_lib_path = mc_dir / "libraries" / rel_path;

      if (fs::exists(full_lib_path)) {
        classpath += fs::weakly_canonical(full_lib_path).string() + sep;
      } else {
        std::cerr << "[WARN] Отсутствует библиотека: " << full_lib_path << '\n';
      }
    }
  }

  // Добавляем сам JAR-файл клиента в конец classpath
  classpath += fs::weakly_canonical(client_jar).string();

  std::string main_class = ver_json["mainClass"].get<std::string>();
  std::string asset_index = ver_json["assetIndex"]["id"].get<std::string>();
  std::string natives_str = fs::weakly_canonical(natives_dir).string();

  return {"-Xmx2G",
          "-Dfile.encoding=UTF-8",
          "-Djava.library.path=" + natives_str,
          "-Djna.tmpdir=" + natives_str,
          "-Dorg.lwjgl.system.SharedLibraryExtractPath=" + natives_str,
          "-Dio.netty.native.workdir=" + natives_str,
          "-Dminecraft.launcher.brand=BobrLauncher",
          "-Dminecraft.launcher.version=1.0",
          "-cp",
          classpath,
          main_class,
          "--username",
          username,
          "--version",
          version_id,
          "--gameDir",
          fs::weakly_canonical(mc_dir).string(),
          "--assetsDir",
          fs::weakly_canonical(assets_dir).string(),
          "--assetIndex",
          asset_index,
          "--uuid",
          "00000000-0000-0000-0000-000000000000",
          "--accessToken",
          "0",
          "--clientId",
          "0",
          "--xuid",
          "0",
          "--userType",
          "legacy",
          "--versionType",
          "release"};
}
void mc_executor::run(INSTANCE &inst) {}
