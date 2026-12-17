#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <string>

class Validator {
public:
    static bool isValidColor(const std::string& color);
    static bool isValidDimension(double value);
    static bool isValidNonNegative(double value);
    static bool isValidAngle(double value);
    static bool isValidCoordinate(double value);
    static bool isValidTransform(const std::string& text);
    static bool isValidDashArray(const std::string& text);
    static bool isValidLineCap(const std::string& text);
    static bool isValidLineJoin(const std::string& text);
    static bool isValidIdentifier(const std::string& text);
    static std::string escapeXml(const std::string& text);
};

#endif
