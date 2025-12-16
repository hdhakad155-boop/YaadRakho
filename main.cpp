#define WEBVIEW_IMPLEMENTATION
#include "webview.h"
#include <fstream>
#include <iostream>

int main() {
    webview::webview w(true, nullptr);
    w.set_title("YaadRakho - Task Manager");
    w.set_size(480, 600, WEBVIEW_HINT_NONE);

    w.bind("external", [&](std::string task) {
        std::ofstream file("tasks.txt", std::ios::app);
        file << task << "\n";
        file.close();
        return "";
    });

    w.navigate("index.html");
    w.run();
    return 0;
}
