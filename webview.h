/*
 * Minimal C++ header-only wrapper for the C WebView library.
 * https://github.com/webview/webview
 */

#pragma once

#include <functional>
#include <memory>
#include <string>

extern "C" {
#include "webview.h"
}

namespace webview {

class webview {
public:
  webview(bool debug = false, void *window = nullptr) {
    w = webview_create(debug ? 1 : 0, window);
  }
  ~webview() { webview_destroy(w); }

  void run() { webview_run(w); }
  void navigate(const std::string &url) { webview_navigate(w, url.c_str()); }
  void set_title(const std::string &title) {
    webview_set_title(w, title.c_str());
  }
  void set_size(int width, int height, int hints) {
    webview_set_size(w, width, height, hints);
  }

  void bind(const std::string &name,
            std::function<std::string(std::string)> fn) {
    auto handler = new std::function<std::string(std::string)>(fn);

    webview_bind(
        w, name.c_str(),
        [](const char *seq, const char *req, void *arg) {
          auto fn =
              static_cast<std::function<std::string(std::string)> *>(arg);
          auto result = (*fn)(req);
          webview_return(static_cast<webview_t>(arg), seq, 0,
                         result.c_str());
        },
        static_cast<void *>(handler));
  }

private:
  webview_t w;
};

} // namespace webview
