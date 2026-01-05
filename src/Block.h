#pragma once

#include "Entity.h"

// =============================================================================
// ブロック (ハテナブロック)
// =============================================================================
struct QuestionBlock : Entity {
    bool hasItem;
    float floatPhase;  // 浮遊アニメーション用

    QuestionBlock(float x_ = 400, float y_ = 200)
        : Entity(x_, y_, 40, 40, 40)
        , hasItem(true), floatPhase(0) {
        z = 50;  // ブロックは空中に浮いている
    }

    void update() override {
        floatPhase += 0.05f;
    }

    bool hit() {
        if (hasItem) {
            hasItem = false;
            return true;  // アイテムを出す
        }
        return false;
    }

    void draw() override {
        // ブロック本体 (黄色のみ)
        if (hasItem) {
            setColor(1.0f, 0.85f, 0.2f);
        } else {
            setColor(0.5f, 0.4f, 0.2f);
        }
        drawRect(x - width/2, y - height/2, width, height);
    }
};
