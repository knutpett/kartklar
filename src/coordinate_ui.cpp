#include "coordinate_ui.hpp"
#include "coordinates.hpp"
#include <imshell/button.hpp>
#include <imshell/themes.hpp>

void CoordinateUi::setup() {
    imshell::SetTheme(imshell::Themes()[0]);
    auto& style = ImGui::GetStyle();
    style.WindowPadding = {16, 16};
    style.FramePadding = {12, 12};
    style.ItemSpacing = {10, 12};
    style.FrameRounding = 10;
    ImGui::GetIO().FontGlobalScale = 1.3f;
}

void CoordinateUi::navigation() {
    if (imshell::Button("Konverter", imshell::ButtonVariant::Primary)) showInformation_ = false;
    ImGui::SameLine();
    if (imshell::Button("Om")) showInformation_ = true;
    ImGui::Separator();
}

void CoordinateUi::result(const char* label, const std::string& value) {
    ImGui::PushID(label);
    ImGui::TextUnformatted(label);
    ImGui::TextWrapped("%s", value.c_str());
    if (imshell::Button("Kopier", imshell::ButtonVariant::Primary, ImVec2(-1, 44))) {
        ImGui::SetClipboardText(value.c_str());
        copied_ = label;
    }
    ImGui::Separator();
    ImGui::PopID();
}

void CoordinateUi::converter() {
    ImGui::TextUnformatted("Koordinater");
    ImGui::TextWrapped("Lim inn posisjonen fra Hvor er, eller desimalgrader med punktum.");
    ImGui::SetNextItemWidth(-1);
    if (ImGui::InputTextMultiline("##position", input_, sizeof input_, ImVec2(-1, 92))) copied_.clear();
    const auto position = parseCoordinates(input_);
    if (!position) {
        ImGui::TextWrapped("Ugyldig posisjon. Eksempel: 59,54806° N, 9,81357° Ø. Breddegrad må være innenfor ±90 og lengdegrad innenfor ±180.");
        return;
    }
    if (!copied_.empty()) ImGui::TextWrapped("Kopiert: %s", copied_.c_str());
    ImGui::BeginChild("formats", ImVec2(0, 0));
    result("Desimalgrader", decimalDegrees(*position));
    result("Grader og desimalminutter", degreesMinutes(*position));
    result("Grader, minutter og sekunder", degreesMinutesSeconds(*position));
    ImGui::TextWrapped("Rekkefølge: breddegrad, lengdegrad. Øst skrives E i resultatene.");
    ImGui::EndChild();
}

void CoordinateUi::information() {
    ImGui::TextWrapped("Konverter en posisjon fra Hvor er til tekst du kan kopiere til en kart-app.");
    ImGui::Spacing();
    ImGui::TextWrapped("Ingen posisjoner sendes over nettet eller lagres av appen. Kopier-knappen legger resultatet på systemets utklippstavle.");
    ImGui::Spacing();
    ImGui::TextWrapped("Appen endrer skrivemåte, ikke koordinatsystem. Den forutsetter geografiske WGS84-koordinater. UTM, kartintegrasjon og direkte deling kommer eventuelt senere.");
    if (imshell::Button("Tilbake")) showInformation_ = false;
}

void CoordinateUi::frame() {
    const auto content = imshell::ContentRect();
    ImGui::SetNextWindowPos(content.pos);
    ImGui::SetNextWindowSize(content.size);
    ImGui::Begin("Koordinater", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings);
    navigation();
    if (showInformation_) information();
    else converter();
    ImGui::End();
}
