#pragma once

#include <TrussC.h>
using namespace tc;

// =============================================================================
// 穴
// =============================================================================
struct Hole {
    float x, y;
    float width, height;

    Hole(float x_, float y_, float w, float h)
        : x(x_), y(y_), width(w), height(h) {}

    bool contains(float px, float py) const {
        return px > x && px < x + width && py > y && py < y + height;
    }

    void draw() {
        // 穴 (空と同じ色で描画)
        setColor(0.4f, 0.7f, 1.0f);
        drawRect(x, y, width, height);
    }
};
