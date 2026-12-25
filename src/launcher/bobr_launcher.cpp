#include "bobr_launcher.h"
#include "file/mc_instancer_manager.h"
#include "network/mc_api_services_provider.h"

bobr_launcher *bobr_launcher::instance{};

bobr_launcher *bobr_launcher::get() { return instance; }

bobr_launcher::bobr_launcher(bobr_launcher *_instance) {
  bobr_launcher::instance = _instance;
}

bobr_launcher::~bobr_launcher() {}

void bobr_launcher::init() {
  _logger.info("Initializing!");

  _inst_manager.scan();
  mc_api_services_provider::download_version_manifest();
  _web_manager.init();

  _logger.info("Initialized!");
}

void bobr_launcher::terminate_screen() { _web_manager.stop(); }

auto main() -> int {
  bobr_launcher launcher(&launcher);
  launcher.init();
};
