#pragma once
#include <imshell/app.hpp>

class CoordinateUi final : public imshell::Delegate {
public:
    void setup() override;
    void frame() override;
private:
    void navigation();
    void converter();
    void information();
    void result(const char* label, const std::string& value);
    char input_[512] = "59,54806° N, 9,81357° Ø";
    bool showInformation_ = false;
    std::string copied_;
};
