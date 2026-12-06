#include "selectable_text.hpp"
#include <imshell/native_view.hpp>
#include <gtk/gtk.h>
#include <algorithm>
#include <string>

namespace {
PangoAttrList* textAttributes(float size) {
    const auto color = ImGui::GetStyleColorVec4(ImGuiCol_Text);
    auto* attributes = pango_attr_list_new();
    pango_attr_list_insert(attributes, pango_attr_family_new("sans"));
    pango_attr_list_insert(attributes, pango_attr_size_new_absolute(size * PANGO_SCALE));
    pango_attr_list_insert(attributes, pango_attr_foreground_new(color.x * 65535, color.y * 65535, color.z * 65535));
    return attributes;
}

float textHeight(const std::string& text, float width, PangoAttrList* attributes) {
    auto* context = pango_font_map_create_context(pango_cairo_font_map_get_default());
    auto* layout = pango_layout_new(context);
    pango_layout_set_text(layout, text.c_str(), -1);
    pango_layout_set_attributes(layout, attributes);
    pango_layout_set_width(layout, std::max(1, static_cast<int>(width * PANGO_SCALE)));
    pango_layout_set_wrap(layout, PANGO_WRAP_WORD_CHAR);
    int height = 0;
    pango_layout_get_pixel_size(layout, nullptr, &height);
    g_object_unref(layout);
    g_object_unref(context);
    return height;
}

void* makeSelectableLabel() {
    GtkWidget* label = gtk_label_new(nullptr);
    gtk_label_set_selectable(GTK_LABEL(label), true);
    gtk_label_set_wrap(GTK_LABEL(label), true);
    gtk_label_set_wrap_mode(GTK_LABEL(label), PANGO_WRAP_WORD_CHAR);
    gtk_label_set_xalign(GTK_LABEL(label), 0);
    gtk_label_set_yalign(GTK_LABEL(label), 0);
    return label;
}
}

void selectableText(const char* id, std::string_view text, float fontSize, float width) {
    const float available = width > 0 ? width : ImGui::GetContentRegionAvail().x;
    const std::string value(text);
    auto* attributes = textAttributes(fontSize);
    const float height = textHeight(value, available, attributes);
    auto* label = GTK_LABEL(imshell::NativeView(id, {available, height}, makeSelectableLabel));
    if (value != gtk_label_get_text(label))
        gtk_label_set_text(label, value.c_str());
    if (!pango_attr_list_equal(gtk_label_get_attributes(label), attributes))
        gtk_label_set_attributes(label, attributes);
    pango_attr_list_unref(attributes);
}
