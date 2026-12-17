"""Check the four generated SVG examples using only Python's standard library.
Run from the project directory: python3 tests/check_outputs.py
"""
from pathlib import Path
import xml.etree.ElementTree as ET

root = Path(__file__).resolve().parents[1]
svg = root / "examples"
ns = "{http://www.w3.org/2000/svg}"

for filename in ("01_rectangle.svg", "02_groups.svg", "03_bezier.svg", "04_rosette_variant3.svg"):
    path = svg / filename
    assert path.exists(), f"File missing: {path}"
    tree = ET.parse(path)
    doc = tree.getroot()
    assert doc.tag == ns + "svg", filename
    assert doc.attrib.get("viewBox"), filename
    assert doc.find(ns + "defs") is not None, filename
    if filename.startswith("01"):
        shape = next(e for e in doc.iter(ns + "rect") if e.get("id") == "main_rectangle")
        transform = shape.get("transform", "")
        assert "translate(" in transform and "rotate(" in transform and "scale(" in transform
    elif filename.startswith("02"):
        groups = list(doc.iter(ns + "g"))
        assert len(groups) >= 4
        assert sum(1 for _ in doc.iter(ns + "circle")) >= 4
    elif filename.startswith("03"):
        shape = next(e for e in doc.iter(ns + "path") if e.get("id") == "bezier_contour")
        d = shape.get("d", "")
        assert all(t in d for t in ("M ", "L ", "C ", "Q ", "Z"))
    elif filename.startswith("04"):
        gradients = list(doc.iter(ns + "radialGradient"))
        assert any(g.get("fx") == "38%" and g.get("fy") == "32%" for g in gradients)
        petals = [e for e in doc.iter(ns + "path") if e.get("id", "").startswith("petal_")]
        assert len(petals) == 12
        assert all(e.get("d", "").count("C ") == 2 for e in petals)
        assert sum(1 for _ in doc.iter(ns + "circle")) >= 4
    print("OK:", filename)
print("All SVG checks passed.")
