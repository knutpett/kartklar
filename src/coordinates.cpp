#include "coordinates.hpp"
#include <cmath>
#include <iomanip>
#include <locale>
#include <regex>
#include <sstream>

namespace {
std::optional<double> parseNumber(std::string text) {
    for (char& character : text)
        if (character == ',') character = '.';
    std::istringstream input(text);
    input.imbue(std::locale::classic());
    double value = 0;
    if (!(input >> value) || !std::isfinite(value)) return std::nullopt;
    return value;
}

std::string formatAngle(double angle, bool latitude, bool seconds) {
    const char direction = latitude ? (angle < 0 ? 'S' : 'N') : (angle < 0 ? 'W' : 'E');
    // Round the whole angle first so minutes and seconds never become 60.
    const long long unitsPerDegree = seconds ? 3600000 : 600000;
    const auto total = std::llround(std::abs(angle) * unitsPerDegree);
    const auto degrees = total / unitsPerDegree;
    const auto remainder = total % unitsPerDegree;
    std::ostringstream output;
    output.imbue(std::locale::classic());
    output << degrees << "° " << std::fixed;
    if (seconds)
        output << remainder / 60000 << "' " << std::setprecision(3)
               << (remainder % 60000) / 1000.0 << "\" ";
    else
        output << std::setprecision(4) << remainder / 10000.0 << "' ";
    output << direction;
    return output.str();
}
}

std::optional<Coordinates> parseCoordinates(std::string_view text) {
    const std::string source(text);
    static const std::regex norwegian(
        R"(^\s*([0-9]+(?:[.,][0-9]+)?)\s*(?:°)?\s*([NSns])\s*[,;]?\s*([0-9]+(?:[.,][0-9]+)?)\s*(?:°)?\s*(Ø|ø|[EWew])\s*$)");
    static const std::regex decimal(
        R"(^\s*([+-]?[0-9]+(?:\.[0-9]+)?)\s*[,;]\s*([+-]?[0-9]+(?:\.[0-9]+)?)\s*$)");
    std::smatch match;
    double latitude = 0;
    double longitude = 0;
    if (std::regex_match(source, match, norwegian)) {
        const auto lat = parseNumber(match[1]);
        const auto lon = parseNumber(match[3]);
        if (!lat || !lon) return std::nullopt;
        latitude = *lat * (match[2] == "S" || match[2] == "s" ? -1 : 1);
        longitude = *lon * (match[4] == "W" || match[4] == "w" ? -1 : 1);
    } else if (std::regex_match(source, match, decimal)) {
        const auto lat = parseNumber(match[1]);
        const auto lon = parseNumber(match[2]);
        if (!lat || !lon) return std::nullopt;
        latitude = *lat;
        longitude = *lon;
    } else return std::nullopt;
    if (std::abs(latitude) > 90 || std::abs(longitude) > 180) return std::nullopt;
    return Coordinates{latitude, longitude};
}

std::string decimalDegrees(Coordinates position) {
    std::ostringstream output;
    output.imbue(std::locale::classic());
    output << std::fixed << std::setprecision(5) << position.latitude << ", " << position.longitude;
    return output.str();
}

std::string degreesMinutes(Coordinates position) {
    return formatAngle(position.latitude, true, false) + ", " + formatAngle(position.longitude, false, false);
}

std::string degreesMinutesSeconds(Coordinates position) {
    return formatAngle(position.latitude, true, true) + ", " + formatAngle(position.longitude, false, true);
}
