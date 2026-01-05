#pragma once

#include "Entity.h"

// =============================================================================
// 敵 (クリボー)
// =============================================================================
struct Goomba : Entity {
    float vx;  // 水平移動速度
    bool squashed;  // 踏まれた状態
    float squashTimer;

    Goomba(float x_ = 700, float y_ = 200)
        : Entity(x_, y_, 28, 28, 25)
        , vx(-1.5f), squashed(false), squashTimer(0) {}

    void update() override {
        if (squashed) {
            squashTimer -= 1;
            if (squashTimer <= 0) {
                alive = false;
            }
            return;
        }

        x += vx;

        // 画面端で折り返し
        if (x < 50 || x > 750) {
            vx = -vx;
        }
    }

    void stomp() {
        squashed = true;
        squashTimer = 30;  // 0.5秒表示してから消える
        depth = 5;  // ぺちゃんこに
    }

    void draw() override {
        if (!alive) return;

        drawShadow();

        if (squashed) {
            // ぺちゃんこ状態 (真上から見た潰れた形)
            setColor(0.5f, 0.3f, 0.1f);
            drawCircle(x, y, width * 0.4f);
        } else {
            // 通常状態 (真上から見たキノコ型)
            setColor(0.6f, 0.35f, 0.1f);  // 茶色
            drawCircle(x, y, width * 0.5f);

            // 足 (左右に小さい円)
            setColor(0.4f, 0.25f, 0.05f);
            drawCircle(x - 10, y, 5);
            drawCircle(x + 10, y, 5);
        }
    }
};
