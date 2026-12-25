#ifndef WEBVIEW_MANAGER_H
#define WEBVIEW_MANAGER_H

#include "webview/webview.h"
class webview_manager {
public:
  webview_manager();

  ~webview_manager();

  void init();

  void stop();

private:
  webview::webview window{true, nullptr};
};

#endif
