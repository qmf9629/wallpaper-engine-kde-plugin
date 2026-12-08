"""Generate the original, minimal font fixture used by test_WPSceneText.cpp.

All digits and the colon are rectangles with 600-unit advances in a 1000-unit em.
Requires fontTools only when regenerating; the C++ test reads the committed TTF.
The generated font is dedicated to the public domain (CC0-1.0).
"""

from pathlib import Path

from fontTools.fontBuilder import FontBuilder
from fontTools.pens.ttGlyphPen import TTGlyphPen

builder = FontBuilder(1000, isTTF=True)
builder.setupGlyphOrder([".notdef", "block"])
builder.setupCharacterMap({ord(char): "block" for char in "0123456789:"})
empty = TTGlyphPen(None).glyph()
pen = TTGlyphPen(None)
pen.moveTo((0, 0))
pen.lineTo((600, 0))
pen.lineTo((600, 720))
pen.lineTo((0, 720))
pen.closePath()
builder.setupGlyf({".notdef": empty, "block": pen.glyph()})
builder.setupHorizontalMetrics({".notdef": (600, 0), "block": (600, 0)})
builder.setupHorizontalHeader(ascent=800, descent=-200)
builder.setupNameTable({
    "familyName": "Scene Text Test",
    "styleName": "Regular",
    "uniqueFontIdentifier": "SceneTextTest-Regular",
    "fullName": "Scene Text Test Regular",
    "psName": "SceneTextTest-Regular",
    "copyright": "Dedicated to the public domain under CC0-1.0.",
})
builder.setupOS2(sTypoAscender=800, sTypoDescender=-200, usWinAscent=800, usWinDescent=200)
builder.setupPost()
builder.setupMaxp()
builder.font["head"].created = builder.font["head"].modified = 2082844800
builder.save(Path(__file__).with_name("scene-text-test.ttf"))
