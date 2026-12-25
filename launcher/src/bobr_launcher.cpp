#include "webview/webview.h"
#include <filesystem>
#include <iostream>
#include <string>

#ifdef _WIN32
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
#else
int main() {
#endif
  try {
    std::filesystem::path f = std::filesystem::weakly_canonical(
        std::filesystem::current_path() / "assets" / "launcher" / "index.html");

    std::string p = "file:///" + f.generic_string();

    webview::webview w(false, nullptr);
    w.set_title("C++ WebView");
    w.set_size(1600, 900, WEBVIEW_HINT_NONE);
    w.set_size(1600, 900, WEBVIEW_HINT_MIN);
    w.set_size(1600, 900, WEBVIEW_HINT_MAX);

    // Открытие URL или локального HTML
    w.navigate(p);
    // Либо: w.set_html("<h1>Привет из C++!</h1>");

    w.run();
  } catch (const webview::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
  return 0;
}
