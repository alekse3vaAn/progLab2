#include "Path.h"
#include "Validator.h"
#include <sstream>
#include <stdexcept>

namespace {
void requireCoord(double a) {
    if (!Validator::isValidCoordinate(a)) throw std::invalid_argument("Bezier coordinate must be finite");
}
}
Path& Path::moveTo(double x, double y) {
    requireCoord(x); requireCoord(y);
    std::ostringstream ss; ss << "M " << x << " " << y;
    if (!d.empty()) d += " ";
    d += ss.str(); return *this;
}
Path& Path::lineTo(double x, double y) {
    requireCoord(x); requireCoord(y);
    std::ostringstream ss; ss << "L " << x << " " << y;
    if (!d.empty()) d += " ";
    d += ss.str(); return *this;
}
Path& Path::cubicTo(double x1, double y1, double x2, double y2, double x3, double y3) {
    requireCoord(x1); requireCoord(y1); requireCoord(x2);
    requireCoord(y2); requireCoord(x3); requireCoord(y3);
    std::ostringstream ss;
    ss << "C " << x1 << " " << y1 << ", " << x2 << " " << y2 << ", " << x3 << " " << y3;
    if (!d.empty()) d += " ";
    d += ss.str(); return *this;
}
Path& Path::quadTo(double x1, double y1, double x2, double y2) {
    requireCoord(x1); requireCoord(y1); requireCoord(x2); requireCoord(y2);
    std::ostringstream ss; ss << "Q " << x1 << " " << y1 << ", " << x2 << " " << y2;
    if (!d.empty()) d += " ";
    d += ss.str(); return *this;
}
Path& Path::closePath() {
    if (!d.empty()) d += " ";
    d += "Z"; return *this;
}
void Path::setStrokeDashArray(const std::string& val) {
    if (!Validator::isValidDashArray(val)) throw std::invalid_argument("invalid stroke-dasharray");
    strokeDashArray = val;
}
void Path::setStrokeLineCap(const std::string& val) {
    if (!Validator::isValidLineCap(val)) throw std::invalid_argument("invalid stroke-linecap");
    strokeLineCap = val;
}
void Path::setStrokeLineJoin(const std::string& val) {
    if (!Validator::isValidLineJoin(val)) throw std::invalid_argument("invalid stroke-linejoin");
    strokeLineJoin = val;
}
const std::string& Path::getD() const { return d; }
const std::string& Path::getStrokeDashArray() const { return strokeDashArray; }
const std::string& Path::getStrokeLineCap() const { return strokeLineCap; }
const std::string& Path::getStrokeLineJoin() const { return strokeLineJoin; }
std::string Path::render(size_t indent) const {
    std::ostringstream ss;
    ss << makeIndent(indent) << "<path d=\"" << Validator::escapeXml(d) << "\"";
    if (!strokeDashArray.empty()) ss << " stroke-dasharray=\"" << strokeDashArray << "\"";
    if (!strokeLineCap.empty()) ss << " stroke-linecap=\"" << strokeLineCap << "\"";
    if (!strokeLineJoin.empty()) ss << " stroke-linejoin=\"" << strokeLineJoin << "\"";
    ss << renderAttributes() << " />\n";
    return ss.str();
}
std::unique_ptr<SVGElement> Path::clone() const { return std::make_unique<Path>(*this); }
