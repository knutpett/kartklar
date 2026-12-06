#include "selectable_text.hpp"
#include <imshell/app.hpp>
#include <gtk/gtk.h>
#include <chrono>
#include <cstdio>
#include <string>

namespace {
struct TextPage : imshell::Delegate {
    void frame() override {
        ImGui::Begin("selection");
        selectableText("coordinate", "59.54806, 9.81357");
        selectableText("unicode", "Øst er E.");
        ImGui::End();
    }
};

bool drawFrame(imshell::App& app) {
    const int previous = ImGui::GetFrameCount();
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (ImGui::GetFrameCount() == previous && std::chrono::steady_clock::now() < deadline) {
        app.renderFrame();
        g_usleep(1000);
    }
    return ImGui::GetFrameCount() > previous;
}

GtkLabel* findLabel(GtkWidget* widget, const char* text) {
    if (GTK_IS_LABEL(widget) && std::string(gtk_label_get_text(GTK_LABEL(widget))) == text)
        return GTK_LABEL(widget);
    for (auto* child = gtk_widget_get_first_child(widget); child; child = gtk_widget_get_next_sibling(child))
        if (auto* label = findLabel(child, text))
            return label;
    return nullptr;
}

struct ClipboardResult {
    bool finished = false;
    std::string text;
};

bool copySelection(GtkLabel* label, int end, const char* expected, imshell::App& app) {
    if (!label || !gtk_label_get_selectable(label)) {
        std::puts("Label missing or not selectable");
        return false;
    }
    gtk_widget_grab_focus(GTK_WIDGET(label));
    gtk_label_select_region(label, 0, end);
    if (!drawFrame(app)) return false;
    int first = 0, last = 0;
    if (!gtk_label_get_selection_bounds(label, &first, &last) || first != 0 || last != end) {
        std::printf("Selection bounds: %d..%d (expected 0..%d)\n", first, last, end);
        return false;
    }
    g_signal_emit_by_name(label, "copy-clipboard");
    ClipboardResult result;
    gdk_clipboard_read_text_async(gdk_display_get_clipboard(gdk_display_get_default()), nullptr,
        [](GObject* source, GAsyncResult* response, gpointer data) {
            auto& result = *static_cast<ClipboardResult*>(data);
            char* text = gdk_clipboard_read_text_finish(GDK_CLIPBOARD(source), response, nullptr);
            result.text = text ? text : "";
            g_free(text);
            result.finished = true;
        }, &result);
    // The callback must finish before the stack-owned result goes out of scope.
    while (!result.finished)
        g_main_context_iteration(nullptr, true);
    if (result.text != expected) std::printf("Clipboard: [%s], expected [%s]\n", result.text.c_str(), expected);
    return result.text == expected;
}
}

int main() {
    TextPage page;
    imshell::App app;
    if (!app.create({.title = "Text selection check", .width = 500, .height = 300}, page)) return 1;
    imshell::ShowWindow();
    if (!drawFrame(app)) { std::puts("No frame rendered"); return 1; }
    auto* root = GTK_WIDGET(gtk_widget_get_root(GTK_WIDGET(app.nativeView())));
    const bool coordinates = copySelection(findLabel(root, "59.54806, 9.81357"), 8, "59.54806", app);
    const bool unicode = copySelection(findLabel(root, "Øst er E."), 1, "Ø", app);
    app.destroy();
    std::printf("Native selection and copy: %s\n", coordinates && unicode ? "passed" : "FAILED");
    return coordinates && unicode ? 0 : 1;
}
