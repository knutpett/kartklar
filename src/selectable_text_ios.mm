#include "selectable_text.hpp"
#include <imshell/native_view.hpp>
#import <UIKit/UIKit.h>
#include <algorithm>
#include <cmath>

namespace {
void* makeSelectableTextView() {
    auto* view = [[UITextView alloc] init];
    view.editable = NO;
    view.selectable = YES;
    view.scrollEnabled = NO;
    view.backgroundColor = UIColor.clearColor;
    view.textContainerInset = UIEdgeInsetsZero;
    view.textContainer.lineFragmentPadding = 0;
    view.dataDetectorTypes = UIDataDetectorTypeNone;
    return (__bridge_retained void*)view;
}
}

void selectableText(const char* id, std::string_view text, float fontSize, float width) {
    const float available = width > 0 ? width : ImGui::GetContentRegionAvail().x;
    NSString* value = [[NSString alloc] initWithBytes:text.data() length:text.size() encoding:NSUTF8StringEncoding];
    UIFont* font = [UIFont systemFontOfSize:fontSize];
    const CGRect bounds = [value boundingRectWithSize:CGSizeMake(available, CGFLOAT_MAX)
        options:NSStringDrawingUsesLineFragmentOrigin | NSStringDrawingUsesFontLeading
        attributes:@{NSFontAttributeName: font} context:nil];
    const float height = std::ceil(std::max(bounds.size.height, font.lineHeight));
    auto* view = (__bridge UITextView*)imshell::NativeView(id, {available, height}, makeSelectableTextView);
    if (![view.text isEqualToString:value])
        view.text = value;
    if (![view.font isEqual:font])
        view.font = font;
    const auto color = ImGui::GetStyleColorVec4(ImGuiCol_Text);
    UIColor* textColor = [UIColor colorWithRed:color.x green:color.y blue:color.z alpha:color.w];
    if (![view.textColor isEqual:textColor])
        view.textColor = textColor;
}
