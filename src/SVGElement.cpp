#include "SVGElement.h"
#include "Validator.h"
#include <stdexcept>

std::string SVGElement::makeIndent(size_t indent) {
    return std::string(indent * 2, ' ');
}
std::string SVGElement::renderAttributes() const {
    std::ostringstream ss;
    if (!id.empty()) ss << " id=\"" << Validator::escapeXml(id) << "\"";
    if (!className.empty()) ss << " class=\"" << Validator::escapeXml(className) << "\"";
    if (!fill.empty()) ss << " fill=\"" << Validator::escapeXml(fill) << "\"";
    if (!stroke.empty()) ss << " stroke=\"" << Validator::escapeXml(stroke) << "\"";
    if (hasStrokeWidth) ss << " stroke-width=\"" << strokeWidth << "\"";
    if (hasOpacity) ss << " opacity=\"" << opacity << "\"";
    if (!transform.empty()) ss << " transform=\"" << Validator::escapeXml(transform) << "\"";
    return ss.str();
}
void SVGElement::setId(const std::string& val) {
    if (!val.empty() && !Validator::isValidIdentifier(val)) throw std::invalid_argument("invalid SVG identifier");
    id = val;
}
void SVGElement::setClassName(const std::string& val) {
    if (!val.empty() && !Validator::isValidIdentifier(val)) throw std::invalid_argument("invalid CSS class name");
    className = val;
}
void SVGElement::setFill(const std::string& val) {
    if (!Validator::isValidColor(val)) throw std::invalid_argument("invalid fill color");
    fill = val;
}
void SVGElement::setStroke(const std::string& val) {
    if (!Validator::isValidColor(val)) throw std::invalid_argument("invalid stroke color");
    stroke = val;
}
void SVGElement::setStrokeWidth(double val) {
    if (!Validator::isValidNonNegative(val)) throw std::invalid_argument("stroke width must be non-negative");
    strokeWidth = val;
    hasStrokeWidth = true;
}
void SVGElement::setOpacity(double val) {
    if (!Validator::isValidNonNegative(val) || val > 1.0) throw std::invalid_argument("opacity must be between 0 and 1");
    opacity = val;
    hasOpacity = true;
}
void SVGElement::setTransform(const std::string& val) {
    if (!Validator::isValidTransform(val)) throw std::invalid_argument("invalid SVG transform");
    transform = val;
}
const std::string& SVGElement::getId() const { return id; }
const std::string& SVGElement::getClassName() const { return className; }
const std::string& SVGElement::getFill() const { return fill; }
const std::string& SVGElement::getStroke() const { return stroke; }
double SVGElement::getStrokeWidth() const { return strokeWidth; }
bool SVGElement::getHasStrokeWidth() const { return hasStrokeWidth; }
double SVGElement::getOpacity() const { return opacity; }
bool SVGElement::getHasOpacity() const { return hasOpacity; }
const std::string& SVGElement::getTransform() const { return transform; }
