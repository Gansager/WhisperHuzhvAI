#pragma once

#include <string>

namespace Color {
    inline std::string wrap(const std::string& code, const std::string& text) {
        return "\x1b[" + code + "m" + text + "\x1b[0m";
    }
    inline std::string green(const std::string& text) { return wrap("32", text); }
    inline std::string blue(const std::string& text) { return wrap("34", text); }
    inline std::string yellow(const std::string& text) { return wrap("33", text); }
    inline std::string red(const std::string& text) { return wrap("31", text); }
}


