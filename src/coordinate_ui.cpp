#include "coordinate_ui.hpp"
#include "coordinates.hpp"
#include "selectable_text.hpp"
#include <imshell/button.hpp>
#include <imshell/embedded.hpp>
#include <imshell/fonts.hpp>
#include <imshell/themes.hpp>
#include <string_view>

namespace {
constexpr float textSize = 17;
constexpr float titleSize = 28;
constexpr float controlHeight = 44;
constexpr float copyWidth = 84;
}

void CoordinateUi::setup() {
    for (const auto& theme : imshell::Themes())
        if (std::string_view(theme.id) == "github-light")
            imshell::SetTheme(theme);

    const auto& font = getEmbeddedFonts()[0];
    imshell::AddFont({{font.data, font.size}}, textSize, false, false);
    auto& style = ImGui::GetStyle();
    style.WindowPadding = {20, 20};
    style.FramePadding = {12, (controlHeight - textSize) / 2};
    style.ItemSpacing = {12, 12};
}

void CoordinateUi::navigation() {
    selectableText("title", showInformation_ ? "Om Kartklar" : "Kartklar", titleSize,
                   ImGui::GetContentRegionAvail().x - copyWidth - ImGui::GetStyle().ItemSpacing.x);
    ImGui::SameLine(ImGui::GetWindowContentRegionMax().x - copyWidth);
    if (imshell::Button(showInformation_ ? "Tilbake" : "Om", imshell::ButtonVariant::Ghost,
                        ImVec2(copyWidth, controlHeight)))
        showInformation_ = !showInformation_;
    ImGui::Separator();
}

void CoordinateUi::result(const char* label, const std::string& value) {
    ImGui::PushID(label);
    ImGui::PushStyleColor(ImGuiCol_Text, imshell::CurrentTheme().mutedForeground);
    selectableText("label", label, textSize,
                   ImGui::GetContentRegionAvail().x - copyWidth - ImGui::GetStyle().ItemSpacing.x);
    ImGui::PopStyleColor();
    ImGui::SameLine(ImGui::GetWindowContentRegionMax().x - copyWidth);
    if (imshell::Button(copied_ == label ? "Kopiert" : "Kopier", imshell::ButtonVariant::Outline,
                        ImVec2(copyWidth, controlHeight))) {
        ImGui::SetClipboardText(value.c_str());
        copied_ = label;
    }
    selectableText("value", value);
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::PopID();
}

void CoordinateUi::converter() {
    selectableText("input-label", "Posisjon fra Hvor er");
    selectableText("instructions", "Lim inn koordinatene. Velg deretter formatet du vil kopiere til kartappen.");
    ImGui::SetNextItemWidth(-1);
    if (ImGui::InputTextMultiline("##position", input_, sizeof input_, ImVec2(-1, 76)))
        copied_.clear();
    const auto position = parseCoordinates(input_);
    if (!position) {
        selectableText("error", "Ugyldig posisjon. Eksempel: 59,54806° N, 9,81357° Ø. Breddegrad må være innenfor ±90 og lengdegrad innenfor ±180.");
        return;
    }
    ImGui::Spacing();
    result("Desimalgrader", decimalDegrees(*position));
    result("Grader og minutter", degreesMinutes(*position));
    result("Grader, minutter, sekunder", degreesMinutesSeconds(*position));
    selectableText("order", "Breddegrad først. Øst skrives E.");
}

void CoordinateUi::information() {
    selectableText("about", "Konverter en posisjon fra Hvor er til tekst du kan kopiere til en kart-app.");
    ImGui::Spacing();
    selectableText("privacy", "Ingen posisjoner sendes over nettet eller lagres av appen. Kopier-knappen legger resultatet på systemets utklippstavle.");
    ImGui::Spacing();
    selectableText("datum", "Appen endrer skrivemåte, ikke koordinatsystem. Den forutsetter geografiske WGS84-koordinater. UTM, kartintegrasjon og direkte deling kommer eventuelt senere.");
}

void CoordinateUi::frame() {
    const auto content = imshell::ContentRect();
    ImGui::SetNextWindowPos(content.pos);
    ImGui::SetNextWindowSize(content.size);
    ImGui::Begin("Koordinater", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings);
    navigation();
    ImGui::BeginChild("content");
    if (showInformation_) information();
    else converter();
    ImGui::EndChild();
    ImGui::End();
}
