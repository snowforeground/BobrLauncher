#include "bobr_launcher.h"
#include "file/file_provider.h"
#include "logger/logger.h"
#include "process/mc_executor.h"
#include "web/webview_manager.h"
#include "webview/webview.h"

#include <boost/process/v1.hpp>
#include <boost/process/v1/pipe.hpp>
#include <filesystem>
#include <iostream>
#include <string>
#include <thread>
#include <webview.h>

webview_manager::webview_manager() {}

webview_manager::~webview_manager() {}

void webview_manager::init() {
  window.set_title("Basic Example");
  window.set_size(480, 320, WEBVIEW_HINT_NONE);

  // WARN: Will be moved to buttons register methods.
  window.bind(
      "onPlay",
      [&](const std::string &id, const std::string &, void *) {
        std::thread([id]() {
          boost::process::v1::ipstream out_stream;
          std::filesystem::path mc_dir = std::filesystem::weakly_canonical(
              std::filesystem::current_path() / "inst" / "MineColonies");
          std::vector<std::string> args =
              build_launch_args(mc_dir, "1.20.1", "SnowFog");

          boost::process::v1::child proc(
              bp::search_path("java").string(),
              build_launch_args(
                  (file_provider::get_current_path() + "/inst/MineColonies/"),
                  "1.20.1", "SCARFU"),
              file_provider::get_current_path() + "/inst/MineColonies/",
              (boost::process::v1::std_out & boost::process::v1::std_err) >
                  out_stream);
          std::string line;
          while (std::getline(out_stream, line)) {
            std::cout << line << std::endl;
          }
          proc.wait();
          bobr_launcher::get()->init();
        }).detach();
      },
      nullptr);

  // WARN: Will be moved to html
  window.navigate("file:///home/snowfog/BobrLauncher/assets/html/index.html");
  window.set_size(1600, 900, WEBVIEW_HINT_MIN);
  window.set_size(1600, 900, WEBVIEW_HINT_MAX);
  window.set_size(1600, 900, WEBVIEW_HINT_NONE);

  // Building

  window.run();
}

void webview_manager::stop() { window.terminate(); }
