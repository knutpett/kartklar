#include "coordinate_ui.hpp"
#include <imshell/ios.h>

@interface PocketController : ImShellViewController
@end
@implementation PocketController {
    CoordinateUi ui_;
    imshell::App app_;
}
- (void)loadView {
    [super loadView];
    imshell::Config config;
    config.title = "Koordinater";
    config.docking = false;
    if (!app_.create(config, ui_))
        std::abort();
}
@end
int main(int argc, char* argv[]) {
    @autoreleasepool {
        return imshell::RunUIKit(argc, argv, [PocketController class]);
    }
}
