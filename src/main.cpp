#include "coordinate_ui.hpp"
#include <cstdio>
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
        for (int i = 0; i < 5 && app.pollEvents(); ++i) app.renderFrame();
        std::puts("smoke: rendered frames");
    } else app.run();
    app.destroy();
}
