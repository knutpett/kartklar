#pragma once
#include <optional>
#include <string>
#include <string_view>

struct Coordinates {
    double latitude;
    double longitude;
};

std::optional<Coordinates> parseCoordinates(std::string_view text);
std::string decimalDegrees(Coordinates position);
std::string degreesMinutes(Coordinates position);
std::string degreesMinutesSeconds(Coordinates position);
