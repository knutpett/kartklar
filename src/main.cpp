#include "coordinate_ui.hpp"
#include <chrono>
#include <cstdio>
#include <thread>
#include <string_view>

int main(int argc, char** argv) {
    bool mobile = false;
    bool smoke = false;
    for (int i = 1; i < argc; ++i) {
        const std::string_view argument(argv[i]);
        if (argument == "--mobile") mobile = true;
        else if (argument == "--smoke") smoke = true;
        else { std::fprintf(stderr, "Usage: pocket_tasks [--mobile] [--smoke]\n"); return 2; }
    }
    CoordinateUi ui;
    imshell::Config config;
    config.title = "Koordinater";
    config.width = mobile ? 393 : 900;
    config.height = mobile ? 852 : 700;
    config.docking = false;
    imshell::App app;
    if (!app.create(config, ui)) return 1;
    if (smoke) {
        imshell::ShowWindow();
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
        while (ImGui::GetFrameCount() < 5 && app.pollEvents() &&
               std::chrono::steady_clock::now() < deadline) {
            app.renderFrame();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        if (ImGui::GetFrameCount() < 5) {
            std::fputs("smoke: failed to render five frames\n", stderr);
            return 1;
        }
        std::puts("smoke: rendered five frames");
    } else app.run();
    app.destroy();
}
