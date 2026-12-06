#include "coordinate_ui.hpp"
#include <imshell/ios.h>
#include <cstdlib>

namespace {
UITextView* findCoordinateText(UIView* view) {
    if ([view isKindOfClass:UITextView.class] &&
        [((UITextView*)view).text isEqualToString:@"59.54806, 9.81357"])
        return (UITextView*)view;
    for (UIView* child in view.subviews)
        if (UITextView* text = findCoordinateText(child))
            return text;
    return nil;
}

bool verifyNativeSelection(UIView* root) {
    UITextView* text = findCoordinateText(root);
    if (!text || !text.selectable || text.editable) return false;
    text.selectedRange = NSMakeRange(0, 8);
    [text copy:nil];
    const bool copied = [UIPasteboard.generalPasteboard.string isEqualToString:@"59.54806"];
    text.selectedRange = NSMakeRange(0, 0);
    return copied;
}
}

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
        if (!verifyNativeSelection(self.view.window)) {
            NSLog(@"Native selection and copy check FAILED");
            std::abort();
        }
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
