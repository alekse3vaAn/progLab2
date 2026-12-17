// Laboratory work 2. SVG vector graphics generator. Variant 3.
// Alexeeva Anna Alexeevna, M3O-212BV-25. C++17, standard library only.
#include <iostream>
#include <sstream>
#include <string>
#include <memory>
#include <cmath>
#include <stdexcept>
#include <cctype>
#include "SVGDocumentBuilder.h"
#include "Rect.h"
#include "Circle.h"
#include "Line.h"
#include "Polyline.h"
#include "Path.h"
#include "Group.h"
#include "Validator.h"

namespace {
constexpr double PI = 3.14159265358979323846;

std::string readText(const std::string& prompt, bool canBeEmpty = false) {
    while (true) {
        std::cout << prompt;
        std::string text;
        if (!std::getline(std::cin, text)) {
            if (std::cin.eof()) throw std::runtime_error("Input ended");
            std::cin.clear();
            std::cout << "Input error. Try again.\n";
            continue;
        }
        if (canBeEmpty || !text.empty()) return text;
        std::cout << "Please enter a non-empty value.\n";
    }
}

template <class T>
T readNumber(const std::string& prompt, double lower, double upper) {
    while (true) {
        std::string text = readText(prompt);
        std::istringstream input(text);
        T value{};
        const bool parsed = static_cast<bool>(input >> value);
        if (parsed) input >> std::ws;
        if (parsed && input.eof() &&
            std::isfinite(static_cast<double>(value)) &&
            static_cast<double>(value) >= lower && static_cast<double>(value) <= upper)
            return value;
        std::cout << "Invalid number. Enter a value from " << lower << " to " << upper << ".\n";
    }
}
int readInt(const std::string& prompt, int low, int high) {
    return readNumber<int>(prompt, low, high);
}
double readDouble(const std::string& prompt, double low, double high) {
    return readNumber<double>(prompt, low, high);
}
std::string readColor(const std::string& prompt) {
    while (true) {
        std::string result = readText(prompt);
        if (Validator::isValidColor(result) && result.compare(0, 5, "url(#") != 0) return result;
        std::cout << "Invalid color. Examples: #A78BFA, #FFF, red, rgb(20,40,120), none.\n";
    }
}
std::string readFileName() {
    while (true) {
        std::string filename = readText("Output SVG filename (example: output.svg): ");
        if (filename.size() > 64) { std::cout << "Filename is too long.\n"; continue; }
        bool ok = true;
        for (unsigned char ch : filename) {
            if (!std::isalnum(ch) && ch != '_' && ch != '-' && ch != '.') ok = false;
        }
        if (filename == "." || filename == ".." || !ok || filename[0] == '.') {
            std::cout << "Only letters, digits, underscore, dash and dot are allowed.\n";
            continue;
        }
        if (filename.size() < 4 || filename.substr(filename.size() - 4) != ".svg")
            filename += ".svg";
        return filename;
    }
}
void save(SVGDocumentBuilder& builder, const std::string& filename) {
    auto doc = builder.build();
    if (!doc.saveToFile(filename)) throw std::runtime_error("Unable to write SVG file: " + filename);
    std::cout << "[Success] Created: " << filename << "\n";
}

std::unique_ptr<Rect> makeBackground(double width, double height, const std::string& color) {
    auto background = std::make_unique<Rect>(0, 0, width, height);
    background->setFill(color);
    return background;
}

void task1() {
    std::cout << "\n--- Task 1: Transformed rectangle ---\n";
    const double canvasW = readDouble("Canvas width (px): ", 100, 10000);
    const double canvasH = readDouble("Canvas height (px): ", 100, 10000);
    const double minX = readDouble("viewBox min-x: ", -10000, 10000);
    const double minY = readDouble("viewBox min-y: ", -10000, 10000);
    const double vbW = readDouble("viewBox width: ", 10, 10000);
    const double vbH = readDouble("viewBox height: ", 10, 10000);
    const double cx = readDouble("Rectangle center x: ", -10000, 10000);
    const double cy = readDouble("Rectangle center y: ", -10000, 10000);
    const double w = readDouble("Rectangle width: ", 1, 10000);
    const double h = readDouble("Rectangle height: ", 1, 10000);
    const double rx = readDouble("Corner radius rx: ", 0, 5000);
    const double ry = readDouble("Corner radius ry: ", 0, 5000);
    const double angle = readDouble("Rotation angle (degrees): ", -3600, 3600);
    const double dx = readDouble("Translation dx: ", -10000, 10000);
    const double dy = readDouble("Translation dy: ", -10000, 10000);
    const double sx = readDouble("Scale x: ", 0.01, 100);
    const double sy = readDouble("Scale y: ", 0.01, 100);
    const auto fill = readColor("Fill color: ");
    const auto stroke = readColor("Stroke color: ");
    const double strokeW = readDouble("Stroke width: ", 0, 100);
    const double opacity = readDouble("Opacity (0-1): ", 0, 1);
    const auto filename = readFileName();

    auto shape = std::make_unique<Rect>(Rect::fromCenter(cx, cy, w, h, rx, ry));
    shape->setId("main_rectangle");
    shape->setFill(fill);
    shape->setStroke(stroke);
    shape->setStrokeWidth(strokeW);
    shape->setOpacity(opacity);
    // Scale and rotate around the object's own center, then move the result.
    std::ostringstream tr;
    tr << "translate(" << dx << " " << dy << ") "
       << "rotate(" << angle << " " << cx << " " << cy << ") "
       << "translate(" << cx << " " << cy << ") "
       << "scale(" << sx << " " << sy << ") "
       << "translate(" << -cx << " " << -cy << ")";
    shape->setTransform(tr.str());

    SVGDocumentBuilder b;
    b.setCanvas(canvasW, canvasH).setViewBox(minX, minY, vbW, vbH);
    auto background = std::make_unique<Rect>(minX, minY, vbW, vbH);
    background->setFill("#F8FAFC");
    b.addElement(std::move(background));
    b.addElement(std::move(shape));
    save(b, filename);
}

void task2() {
    std::cout << "\n--- Task 2: Nested groups / Composite ---\n";
    const double w = readDouble("Canvas width (px): ", 100, 10000);
    const double h = readDouble("Canvas height (px): ", 100, 10000);
    const int n = readInt("Nesting levels N (at least 2): ", 2, 20);
    const double stepScale = readDouble("Scale factor per level (0.2-0.95): ", 0.2, 0.95);
    const double stepShift = readDouble("Shift step per level: ", -200, 200);
    const double dx = readDouble("Main group shift dx: ", -5000, 5000);
    const double dy = readDouble("Main group shift dy: ", -5000, 5000);
    const double angle = readDouble("Main group rotation: ", -3600, 3600);
    const auto filename = readFileName();

    SVGDocumentBuilder b;
    b.setCanvas(w,h).setViewBox(0,0,w,h);
    b.addElement(makeBackground(w,h,"#F8FAFC"));
    auto root = std::make_unique<Group>();
    root->setId("root_group");
    std::ostringstream rtr;
    rtr << "translate(" << w/2 + dx << " " << h/2 + dy << ") rotate(" << angle << ")";
    root->setTransform(rtr.str());
    Group* current = root.get();
    for (int i = 0; i < n; ++i) {
        // Child geometry uses local coordinates; parent transformations propagate.
        auto rect = std::make_unique<Rect>(-120,-120,240,240,16,16);
        rect->setId("square_" + std::to_string(i + 1));
        rect->setFill("none");
        rect->setStroke(i%2 ? "#7C3AED" : "#2563EB");
        rect->setStrokeWidth(4);
        rect->setOpacity(0.94);
        current->add(std::move(rect));
        auto c = std::make_unique<Circle>(0,0,85);
        c->setFill(i%2 ? "#F5D0FE" : "#BAE6FD");
        c->setStroke(i%2 ? "#A855F7" : "#0284C7");
        c->setStrokeWidth(2);
        c->setOpacity(0.48);
        current->add(std::move(c));
        if (i + 1 < n) {
            auto child = std::make_unique<Group>();
            child->setId("nested_group_" + std::to_string(i + 1));
            std::ostringstream ctr;
            ctr << "translate(" << stepShift << " " << stepShift * 0.40 << ") "
                << "rotate(18) scale(" << stepScale << " " << stepScale << ")";
            child->setTransform(ctr.str());
            Group* next = child.get();
            current->add(std::move(child));
            current = next;
        }
    }
    b.addElement(std::move(root));
    save(b,filename);
}

void task3() {
    std::cout << "\n--- Task 3: M, L, C, Q, Z / Bezier path ---\n";
    const double w = readDouble("Canvas width: ",100,10000);
    const double h = readDouble("Canvas height: ",100,10000);
    const double x0 = readDouble("Start x0: ",-10000,10000);
    const double y0 = readDouble("Start y0: ",-10000,10000);
    const double xl = readDouble("Line destination x: ",-10000,10000);
    const double yl = readDouble("Line destination y: ",-10000,10000);
    const double x1 = readDouble("Cubic control 1 x: ",-10000,10000);
    const double y1 = readDouble("Cubic control 1 y: ",-10000,10000);
    const double x2 = readDouble("Cubic control 2 x: ",-10000,10000);
    const double y2 = readDouble("Cubic control 2 y: ",-10000,10000);
    const double x3 = readDouble("Cubic end x: ",-10000,10000);
    const double y3 = readDouble("Cubic end y: ",-10000,10000);
    const double xq = readDouble("Quadratic control x: ",-10000,10000);
    const double yq = readDouble("Quadratic control y: ",-10000,10000);
    const double xe = readDouble("Quadratic end x: ",-10000,10000);
    const double ye = readDouble("Quadratic end y: ",-10000,10000);
    const int close = readInt("Close path Z? (1 yes, 0 no): ",0,1);
    const auto stroke = readColor("Stroke color: ");
    const double strokeW = readDouble("Stroke width: ",0,100);
    const auto fill = readColor("Fill color: ");
    std::string dash;
    while (true) {
        dash = readText("stroke-dasharray (e.g. 8,6 or empty): ",true);
        if (Validator::isValidDashArray(dash)) break;
        std::cout << "Use non-negative numbers separated by commas or spaces.\n";
    }
    std::string cap;
    while (true) {
        cap = readText("stroke-linecap (round/square/butt or empty): ",true);
        if (Validator::isValidLineCap(cap)) break;
        std::cout << "Choose round, square, butt or leave empty.\n";
    }
    std::string join;
    while (true) {
        join = readText("stroke-linejoin (round/bevel/miter or empty): ",true);
        if (Validator::isValidLineJoin(join)) break;
        std::cout << "Choose round, bevel, miter or leave empty.\n";
    }
    const auto filename = readFileName();

    auto path = std::make_unique<Path>();
    path->setId("bezier_contour");
    path->moveTo(x0,y0).lineTo(xl,yl).cubicTo(x1,y1,x2,y2,x3,y3).quadTo(xq,yq,xe,ye);
    if (close) path->closePath();
    path->setFill(fill);
    path->setStroke(stroke);
    path->setStrokeWidth(strokeW);
    path->setStrokeDashArray(dash);
    path->setStrokeLineCap(cap);
    path->setStrokeLineJoin(join);
    SVGDocumentBuilder b;
    b.setCanvas(w,h).setViewBox(0,0,w,h);
    b.addElement(makeBackground(w,h,"#F8FAFC"));
    b.addElement(std::move(path));
    save(b,filename);
}

std::string makeGradient(const std::string& id, const std::string& c0,
                         const std::string& c1, const std::string& c2,
                         double fx, double fy) {
    std::ostringstream xml;
    xml << "<radialGradient id=\"" << id << "\" cx=\"50%\" cy=\"50%\" r=\"70%\" fx=\""
        << fx << "%\" fy=\"" << fy << "%\">\n"
        << "      <stop offset=\"0%\" stop-color=\"" << c0 << "\" stop-opacity=\"1\"/>\n"
        << "      <stop offset=\"48%\" stop-color=\"" << c1 << "\" stop-opacity=\"0.98\"/>\n"
        << "      <stop offset=\"100%\" stop-color=\"" << c2 << "\" stop-opacity=\"0.93\"/>\n"
        << "    </radialGradient>";
    return xml.str();
}

void variant3() {
    std::cout << "\n--- Variant 3: Dynamic radial-gradient rosette ---\n";
    const double w = readDouble("Canvas width: ",400,10000);
    const double h = readDouble("Canvas height: ",400,10000);
    const int k = readInt("Petal count K (6-72): ",6,72);
    const double fx = readDouble("Gradient focus fx (0-100%): ",0,100);
    const double fy = readDouble("Gradient focus fy (0-100%): ",0,100);
    const auto inner = readColor("Gradient center color: ");
    const auto middle = readColor("Gradient middle color: ");
    const auto outer = readColor("Gradient edge color: ");
    const auto filename = readFileName();

    const double cx = w / 2.0;
    const double cy = h / 2.0;
    const double size = std::min(w,h) / 600.0;
    const double outerRadius = 258.0 * size;
    const double innerRadius = 48.0 * size;
    const double halfWidth = (std::min)(85.0, 252.0 * std::sin(PI / k) * 0.95) * size;
    SVGDocumentBuilder b;
    b.setCanvas(w,h).setViewBox(0,0,w,h);
    b.addDef(makeGradient("petalGradient",inner,middle,outer,fx,fy));
    b.addDef(makeGradient("heartGradient","#FFFBEB","#FDE68A","#D97706",45,34));
    b.addElement(makeBackground(w,h,"#0F172A"));

    auto root = std::make_unique<Group>();
    root->setId("mandala_root");
    std::ostringstream tr;
    tr << "translate(" << cx << " " << cy << ")";
    root->setTransform(tr.str());

    auto border = std::make_unique<Circle>(0,0,276*size);
    border->setFill("none"); border->setStroke("#C4B5FD");
    border->setStrokeWidth(1.7*size); border->setOpacity(0.48);
    root->add(std::move(border));

    for (int i = 0; i < k; ++i) {
        auto petalGroup = std::make_unique<Group>();
        petalGroup->setId("petal_group_" + std::to_string(i + 1));
        std::ostringstream rotation;
        rotation << "rotate(" << 360.0 * i / k << ")";
        petalGroup->setTransform(rotation.str());
        // Each petal consists of TWO mirror-image cubic Bezier curves.
        auto petal = std::make_unique<Path>();
        petal->setId("petal_" + std::to_string(i + 1));
        petal->moveTo(0,-innerRadius)
             .cubicTo(-halfWidth,-116*size,-halfWidth*0.91,-218*size,0,-outerRadius)
             .cubicTo(halfWidth*0.91,-218*size,halfWidth,-116*size,0,-innerRadius)
             .closePath();
        petal->setFill("url(#petalGradient)");
        petal->setStroke("#E9D5FF");
        petal->setStrokeWidth(2.0*size);
        petal->setOpacity(i%2 == 0 ? 0.99 : 0.91);
        petalGroup->add(std::move(petal));
        // A shorter central line enhances the layered floral look.
        auto vein = std::make_unique<Path>();
        vein->moveTo(0,-74*size).quadTo(-8*size,-168*size,0,-228*size);
        vein->setFill("none"); vein->setStroke("#FFFFFF");
        vein->setStrokeWidth(1.4*size); vein->setOpacity(0.34);
        petalGroup->add(std::move(vein));
        root->add(std::move(petalGroup));
    }

    for (int i = 0; i < k; ++i) {
        auto bead = std::make_unique<Circle>(0, -274*size, 3.2*size);
        bead->setFill("#FDE68A"); bead->setOpacity(0.85);
        std::ostringstream rot; rot << "rotate(" << 360.0*i/k << ")";
        bead->setTransform(rot.str());
        root->add(std::move(bead));
    }
    auto ring = std::make_unique<Circle>(0,0,59*size);
    ring->setFill("#312E81"); ring->setStroke("#E9D5FF");
    ring->setStrokeWidth(3.2*size); ring->setOpacity(0.96);
    root->add(std::move(ring));
    auto ring2 = std::make_unique<Circle>(0,0,43*size);
    ring2->setFill("url(#heartGradient)"); ring2->setStroke("#FEF3C7");
    ring2->setStrokeWidth(2.8*size); ring2->setOpacity(0.94);
    root->add(std::move(ring2));
    auto ring3 = std::make_unique<Circle>(0,0,20*size);
    ring3->setFill("#6D28D9"); ring3->setStroke("#FFF7ED");
    ring3->setStrokeWidth(2.6*size); root->add(std::move(ring3));
    auto dot = std::make_unique<Circle>(0,0,7*size);
    dot->setFill("#FDE68A"); root->add(std::move(dot));
    b.addElement(std::move(root));
    save(b,filename);
}
}

int main() {
    try {
        while (true) {
            std::cout << "\n=== SVG Vector Graphics Generator | C++17 ===\n"
                      << "1. Rotated and scaled rectangle (Rect)\n"
                      << "2. Hierarchical groups (Composite)\n"
                      << "3. Bezier contour (Path: M, L, C, Q, Z)\n"
                      << "4. VARIANT 3: radial-gradient rosette\n"
                      << "0. Exit\n";
            const int choice = readInt("Choose an option: ",0,4);
            switch (choice) {
                case 1: task1(); break;
                case 2: task2(); break;
                case 3: task3(); break;
                case 4: variant3(); break;
                case 0: std::cout << "Goodbye!\n"; return 0;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "[Error] " << e.what() << "\n";
        return 1;
    }
}
