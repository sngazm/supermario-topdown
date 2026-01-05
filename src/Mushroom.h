#pragma once

#include "Entity.h"

// =============================================================================
// アイテム (キノコ)
// =============================================================================
struct Mushroom : Entity {
    float vy;
    bool collected;

    Mushroom(float x_, float y_, float z_)
        : Entity(x_, y_, 24, 24, 20)
        , vy(0), collected(false) {
        z = z_;
        vz = 5;  // 出現時に飛び出す
    }

    void update() override {
        if (collected) return;

        // 物理
        z += vz;
        vz -= 0.4f;
        if (z <= 0) {
            z = 0;
            vz = 0;
        }

        // 横移動
        x += 1.0f;
        if (x > 800) alive = false;
    }

    void collect() {
        collected = true;
        alive = false;
    }

    void draw() override {
        if (!alive || collected) return;

        drawShadow();

        // キノコの傘 (真上から見た円)
        setColor(1.0f, 0.2f, 0.1f);  // 赤
        drawCircle(x, y, width * 0.5f);

        // 白い点々
        setColor(1, 1, 1);
        drawCircle(x - 4, y - 4, 3);
        drawCircle(x + 4, y - 4, 3);
        drawCircle(x - 4, y + 4, 3);
        drawCircle(x + 4, y + 4, 3);
    }
};
