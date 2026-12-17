#include "Validator.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <sstream>
#include <vector>

namespace {
std::string lowercase(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return value;
}

bool readNumberSequence(const std::string& text, std::vector<double>& values) {
    std::string normalized = text;
    for (char& ch : normalized) {
        if (ch == ',') ch = ' ';
    }
    std::istringstream stream(normalized);
    double n = 0;
    while (stream >> n) {
        if (!std::isfinite(n)) return false;
        values.push_back(n);
    }
    return stream.eof() && !values.empty();
}

bool isNumberByte(const std::string& s) {
    if (s.empty()) return false;
    for (unsigned char ch : s) if (!std::isdigit(ch)) return false;
    return true;
}
}

bool Validator::isValidIdentifier(const std::string& text) {
    if (text.empty() || !std::isalpha(static_cast<unsigned char>(text[0]))) return false;
    for (unsigned char ch : text) {
        if (!std::isalnum(ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool Validator::isValidColor(const std::string& color) {
    if (color.empty()) return false;
    if (color[0] == '#') {
        if (color.size() != 4 && color.size() != 7) return false;
        for (size_t i = 1; i < color.size(); ++i)
            if (!std::isxdigit(static_cast<unsigned char>(color[i]))) return false;
        return true;
    }
    if (color.size() > 6 && color.compare(0, 5, "url(#") == 0 && color.back() == ')')
        return isValidIdentifier(color.substr(5, color.size() - 6));
    const auto lower = lowercase(color);
    if (lower.compare(0, 4, "rgb(") == 0 && lower.back() == ')') {
        std::string s = lower.substr(4, lower.size() - 5);
        std::vector<std::string> parts;
        std::istringstream stream(s);
        std::string part;
        while (std::getline(stream, part, ',')) {
            part.erase(std::remove_if(part.begin(), part.end(), [](unsigned char ch){return std::isspace(ch);}), part.end());
            parts.push_back(part);
        }
        if (parts.size() != 3) return false;
        for (const auto& p : parts) {
            if (!isNumberByte(p)) return false;
            if (p.size() > 3) return false;
            if (std::stoi(p) > 255) return false;
        }
        return true;
    }
    static const std::vector<std::string> names = {
        "black", "white", "red", "green", "blue", "yellow", "cyan", "magenta",
        "gray", "grey", "orange", "purple", "pink", "brown", "gold", "silver",
        "navy", "teal", "lime", "maroon", "olive", "aqua", "fuchsia",
        "none", "transparent", "rebeccapurple"
    };
    return std::find(names.begin(), names.end(), lower) != names.end();
}

bool Validator::isValidDimension(double value) { return std::isfinite(value) && value > 0.0; }
bool Validator::isValidNonNegative(double value) { return std::isfinite(value) && value >= 0.0; }
bool Validator::isValidAngle(double value) { return std::isfinite(value); }
bool Validator::isValidCoordinate(double value) { return std::isfinite(value); }

bool Validator::isValidTransform(const std::string& text) {
    if (text.empty()) return true;
    size_t i = 0;
    bool found = false;
    while (i < text.size()) {
        while (i < text.size() && std::isspace(static_cast<unsigned char>(text[i]))) ++i;
        if (i == text.size()) break;
        const size_t a = i;
        while (i < text.size() && std::isalpha(static_cast<unsigned char>(text[i]))) ++i;
        const std::string cmd = text.substr(a, i - a);
        while (i < text.size() && std::isspace(static_cast<unsigned char>(text[i]))) ++i;
        if (i == text.size() || text[i] != '(') return false;
        ++i;
        const size_t b = i;
        while (i < text.size() && text[i] != ')') ++i;
        if (i == text.size()) return false;
        std::vector<double> args;
        if (!readNumberSequence(text.substr(b, i - b), args)) return false;
        ++i;
        if (cmd == "translate" || cmd == "scale") {
            if (args.size() != 1 && args.size() != 2) return false;
        } else if (cmd == "rotate") {
            if (args.size() != 1 && args.size() != 3) return false;
        } else if (cmd == "matrix") {
            if (args.size() != 6) return false;
            if (std::fabs(args[0] * args[3] - args[1] * args[2]) < 1e-12) return false;
        } else return false;
        found = true;
        if (i < text.size() && text[i] != ' ' && text[i] != '\t') return false;
    }
    return found;
}

bool Validator::isValidDashArray(const std::string& text) {
    if (text.empty()) return true;
    std::vector<double> nums;
    if (!readNumberSequence(text, nums)) return false;
    bool hasPositive = false;
    for (double n : nums) {
        if (n < 0) return false;
        if (n > 0) hasPositive = true;
    }
    return hasPositive;
}

bool Validator::isValidLineCap(const std::string& text) {
    return text.empty() || text == "butt" || text == "round" || text == "square";
}

bool Validator::isValidLineJoin(const std::string& text) {
    return text.empty() || text == "miter" || text == "round" || text == "bevel";
}

std::string Validator::escapeXml(const std::string& text) {
    std::string out;
    for (char ch : text) {
        switch (ch) {
            case '&': out += "&amp;"; break;
            case '"': out += "&quot;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '\'': out += "&apos;"; break;
            default: out += ch; break;
        }
    }
    return out;
}
