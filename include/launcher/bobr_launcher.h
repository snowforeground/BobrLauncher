#ifndef BOBR_LAUNCHER_H
#define BOBR_LAUNCHER_H

#include "file/mc_instancer_manager.h"
#include "logger/logger.h"
#include "web/webview_manager.h"

class bobr_launcher {
public:
  static bobr_launcher *get();

  bobr_launcher(bobr_launcher *_instance);

  ~bobr_launcher();

  void init();

  void terminate_screen();

private:
  static bobr_launcher *instance;

  logger _logger;
  mc_instancer_manager _inst_manager;
  webview_manager _web_manager;
};

#endif
