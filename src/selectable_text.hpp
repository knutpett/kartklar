#pragma once
#include <string_view>

// Native, read-only text with selection and the platform's copy actions.
void selectableText(const char* id, std::string_view text, float fontSize = 17, float width = 0);
