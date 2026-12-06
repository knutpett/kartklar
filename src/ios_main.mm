#include "coordinate_ui.hpp"
#include <imshell/ios.h>
#include <cstdlib>

@interface PocketController : ImShellViewController
@end
@implementation PocketController {
    CoordinateUi ui_;
    imshell::App app_;
    bool reportedFrame_;
}
- (void)loadView {
    [super loadView];
    imshell::Config config;
    config.title = "Koordinater";
    config.docking = false;
    if (!app_.create(config, ui_))
        std::abort();
}
- (void)drawInMTKView:(MTKView*)view {
    [super drawInMTKView:view];
    if (!reportedFrame_ && ImGui::GetFrameCount() >= 3 &&
        [NSProcessInfo.processInfo.arguments containsObject:@"--smoke"]) {
        NSString* documents = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES).firstObject;
        NSString* marker = [documents stringByAppendingPathComponent:@"simulator-ready"];
        NSError* error = nil;
        if ([@"rendered" writeToFile:marker atomically:YES encoding:NSUTF8StringEncoding error:&error])
            reportedFrame_ = true;
        else
            NSLog(@"Failed to write simulator readiness marker: %@", error);
    }
}
@end
int main(int argc, char* argv[]) {
    @autoreleasepool {
        return imshell::RunUIKit(argc, argv, [PocketController class]);
    }
}
