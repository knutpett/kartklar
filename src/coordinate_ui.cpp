#include "coordinate_ui.hpp"
#include "coordinates.hpp"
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
    ImGui::PushFont(nullptr, titleSize);
    ImGui::TextUnformatted(showInformation_ ? "Om Kartklar" : "Kartklar");
    ImGui::PopFont();
    ImGui::SameLine(ImGui::GetWindowContentRegionMax().x - copyWidth);
    if (imshell::Button(showInformation_ ? "Tilbake" : "Om", imshell::ButtonVariant::Ghost,
                        ImVec2(copyWidth, controlHeight)))
        showInformation_ = !showInformation_;
    ImGui::Separator();
}

void CoordinateUi::result(const char* label, const std::string& value) {
    ImGui::PushID(label);
    ImGui::AlignTextToFramePadding();
    ImGui::TextColored(imshell::CurrentTheme().mutedForeground, "%s", label);
    ImGui::SameLine(ImGui::GetWindowContentRegionMax().x - copyWidth);
    if (imshell::Button(copied_ == label ? "Kopiert" : "Kopier", imshell::ButtonVariant::Outline,
                        ImVec2(copyWidth, controlHeight))) {
        ImGui::SetClipboardText(value.c_str());
        copied_ = label;
    }
    ImGui::TextWrapped("%s", value.c_str());
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::PopID();
}

void CoordinateUi::converter() {
    ImGui::TextUnformatted("Posisjon fra Hvor er");
    ImGui::TextWrapped("Lim inn koordinatene. Velg deretter formatet du vil kopiere til kartappen.");
    ImGui::SetNextItemWidth(-1);
    if (ImGui::InputTextMultiline("##position", input_, sizeof input_, ImVec2(-1, 76)))
        copied_.clear();
    const auto position = parseCoordinates(input_);
    if (!position) {
        ImGui::TextWrapped("Ugyldig posisjon. Eksempel: 59,54806° N, 9,81357° Ø. Breddegrad må være innenfor ±90 og lengdegrad innenfor ±180.");
        return;
    }
    ImGui::Spacing();
    result("Desimalgrader", decimalDegrees(*position));
    result("Grader og minutter", degreesMinutes(*position));
    result("Grader, minutter, sekunder", degreesMinutesSeconds(*position));
    ImGui::TextWrapped("Breddegrad først. Øst skrives E.");
}

void CoordinateUi::information() {
    ImGui::TextWrapped("Konverter en posisjon fra Hvor er til tekst du kan kopiere til en kart-app.");
    ImGui::Spacing();
    ImGui::TextWrapped("Ingen posisjoner sendes over nettet eller lagres av appen. Kopier-knappen legger resultatet på systemets utklippstavle.");
    ImGui::Spacing();
    ImGui::TextWrapped("Appen endrer skrivemåte, ikke koordinatsystem. Den forutsetter geografiske WGS84-koordinater. UTM, kartintegrasjon og direkte deling kommer eventuelt senere.");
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
