#pragma once

#include <cstdint>
#include <cstdio>
#include <string>

#include "core/pokemon/pokemon.h"
#include "ds/gfx/canvas.h"

// Theme colours, layout constants, touch-zone identifiers and small helpers
// shared by the UI source files (app.cpp, trainer_bag_ui.cpp).
namespace pktool::ui::detail {

using gfx::Align;
using gfx::Canvas;
using gfx::Color;
using gfx::kFontLarge;
using gfx::kFontSmall;
using gfx::rgb;

// ----- Theme (DS Y Ecosystem: DS Dark / DS Light) ----------------------------

inline Color kBackground = rgb(21, 23, 28);
inline Color kGridLine = rgb(26, 29, 36);
inline Color kTitleBar = rgb(15, 17, 21);
inline Color kStatusBar = rgb(24, 27, 34);
inline Color kPanel = rgb(32, 35, 43);
inline Color kPanelDark = rgb(24, 27, 34);
inline Color kBoxArea = rgb(26, 29, 37);
inline Color kBoxGrid = rgb(40, 44, 55);
inline Color kBorder = rgb(52, 57, 70);
inline Color kBorderLight = rgb(148, 156, 172);
inline Color kAccent = rgb(96, 165, 250);
inline Color kCursor = rgb(235, 92, 110);
inline Color kText = rgb(238, 240, 246);
inline Color kMuted = rgb(148, 156, 172);
inline Color kDim = rgb(100, 108, 124);
inline Color kGreen = rgb(74, 222, 128);
inline Color kYellow = rgb(250, 204, 21);
inline Color kRed = rgb(235, 92, 110);
inline Color kMale = rgb(96, 165, 250);
inline Color kFemale = rgb(244, 114, 182);
inline Color kSelectedRow = rgb(46, 51, 63);
inline Color kCartBody = rgb(40, 44, 54);
inline Color kCartLabel = rgb(56, 63, 78);
inline Color kHintPillText = rgb(15, 17, 21);

inline void applyTheme(bool dark) {
    if (dark) {
        kBackground = rgb(21, 23, 28);
        kGridLine = rgb(26, 29, 36);
        kTitleBar = rgb(15, 17, 21);
        kStatusBar = rgb(24, 27, 34);
        kPanel = rgb(32, 35, 43);
        kPanelDark = rgb(24, 27, 34);
        kBoxArea = rgb(26, 29, 37);
        kBoxGrid = rgb(40, 44, 55);
        kBorder = rgb(52, 57, 70);
        kBorderLight = rgb(148, 156, 172);
        kAccent = rgb(96, 165, 250);
        kCursor = rgb(235, 92, 110);
        kText = rgb(238, 240, 246);
        kMuted = rgb(148, 156, 172);
        kDim = rgb(100, 108, 124);
        kGreen = rgb(74, 222, 128);
        kYellow = rgb(250, 204, 21);
        kRed = rgb(235, 92, 110);
        kMale = rgb(96, 165, 250);
        kFemale = rgb(244, 114, 182);
        kSelectedRow = rgb(46, 51, 63);
        kCartBody = rgb(40, 44, 54);
        kCartLabel = rgb(56, 63, 78);
        kHintPillText = rgb(15, 17, 21);
    } else {
        kBackground = rgb(242, 244, 248);
        kGridLine = rgb(232, 236, 242);
        kTitleBar = rgb(230, 233, 240);
        kStatusBar = rgb(236, 239, 245);
        kPanel = rgb(255, 255, 255);
        kPanelDark = rgb(238, 241, 247);
        kBoxArea = rgb(246, 248, 252);
        kBoxGrid = rgb(214, 220, 232);
        kBorder = rgb(206, 212, 224);
        kBorderLight = rgb(96, 104, 120);
        kAccent = rgb(37, 99, 235);
        kCursor = rgb(220, 38, 68);
        kText = rgb(22, 25, 32);
        kMuted = rgb(92, 100, 116);
        kDim = rgb(134, 142, 158);
        kGreen = rgb(22, 163, 74);
        kYellow = rgb(180, 118, 4);
        kRed = rgb(220, 38, 68);
        kMale = rgb(37, 99, 235);
        kFemale = rgb(219, 39, 119);
        kSelectedRow = rgb(218, 226, 242);
        kCartBody = rgb(224, 229, 240);
        kCartLabel = rgb(206, 214, 230);
        kHintPillText = rgb(255, 255, 255);
    }
}

constexpr int kTitleHeight = 18;
constexpr int kStatusTop = 18;
constexpr int kStatusHeight = 15;
constexpr int kBodyTop = kStatusTop + kStatusHeight;
constexpr int kHintTop = 176;

// Touch zone identifiers. Values below kZoneItem are key masks.
constexpr int kZoneItem = 0x10000;       // + index (tile, row, cell)
constexpr int kZonePrevBox = 0x20000;
constexpr int kZoneNextBox = 0x20001;
constexpr int kZoneDecrease = 0x30000;   // + editor row
constexpr int kZoneIncrease = 0x40000;   // + editor row
constexpr int kZoneBoxTitle = 0x50000;   // box name: tap to rename
constexpr int kZoneBadge = 0x60000;      // + badge index (trainer screen)

inline int wrap(int value, int count) {
    if (count <= 0) {
        return 0;
    }
    return (value % count + count) % count;
}

inline int clampInt(int value, int low, int high) {
    return value < low ? low : (value > high ? high : value);
}

inline std::string twoDigits(int value) {
    char buffer[12];  // any int fits
    std::snprintf(buffer, sizeof(buffer), "%02d", value);
    return buffer;
}

// 1234567 -> "1,234,567".
inline std::string groupDigits(uint32_t value) {
    std::string digits = std::to_string(value);
    std::string out;
    int count = 0;
    for (size_t i = digits.size(); i-- > 0;) {
        out.insert(out.begin(), digits[i]);
        if (++count % 3 == 0 && i > 0) out.insert(out.begin(), ',');
    }
    return out;
}

inline Color genderColor(pokemon::Gender gender) {
    return gender == pokemon::Gender::Female ? kFemale : kMale;
}

// Small gender glyphs (the fonts have no male/female signs). 7x7 bitmaps, bit 0 = left.
inline void drawGenderGlyph(Canvas& c, int x, int y, pokemon::Gender gender) {
    static const uint8_t kMaleRows[7] = {0x78, 0x60, 0x50, 0x0E, 0x11, 0x11, 0x0E};
    static const uint8_t kFemaleRows[7] = {0x0E, 0x11, 0x11, 0x0E, 0x04, 0x1F, 0x04};
    if (gender == pokemon::Gender::Genderless) {
        return;
    }
    const uint8_t* rows = gender == pokemon::Gender::Male ? kMaleRows : kFemaleRows;
    for (int r = 0; r < 7; ++r) {
        for (int b = 0; b < 7; ++b) {
            if (rows[r] & (1 << b)) {
                c.pixel(x + b, y + r, genderColor(gender));
            }
        }
    }
}

// 7x7 star marking shiny Pokémon.
inline void drawStar(Canvas& c, int x, int y, Color color) {
    static const uint8_t kRows[7] = {0x08, 0x08, 0x7F, 0x3E, 0x1C, 0x36, 0x41};
    for (int r = 0; r < 7; ++r) {
        for (int b = 0; b < 7; ++b) {
            if (kRows[r] & (1 << b)) {
                c.pixel(x + b, y + r, color);
            }
        }
    }
}

}  // namespace pktool::ui::detail
