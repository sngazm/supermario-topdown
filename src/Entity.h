#pragma once

#include <TrussC.h>
using namespace std;
using namespace tc;

// =============================================================================
// 高さ情報を持つゲームオブジェクトの基底クラス
// =============================================================================
struct Entity {
    float x, y;      // 位置 (地面上の座標)
    float z;         // 高さ (0=地面, >0=空中)
    float vz;        // 垂直速度
    float width, height;  // サイズ (真上から見た幅と奥行き)
    float depth;     // 立体的な高さ (見た目の厚み)
    bool alive;

    Entity(float x_ = 0, float y_ = 0, float w = 30, float h = 30, float d = 20)
        : x(x_), y(y_), z(0), vz(0), width(w), height(h), depth(d), alive(true) {}

    virtual ~Entity() = default;
    virtual void update() {}
    virtual void draw() {}

    // 影を描画 (高さに応じて位置とサイズが変化)
    void drawShadow() {
        float shadowOffset = z * 0.3f;
        float shadowScale = 1.0f / (1.0f + z * 0.01f);
        setColor(0, 0, 0, 0.3f * shadowScale);
        drawEllipse(x, y + shadowOffset, width * 0.5f * shadowScale, height * 0.3f * shadowScale);
    }

    // バウンディングボックス衝突判定 (2D, 地面投影)
    bool overlaps2D(const Entity& other) const {
        return fabs(x - other.x) < (width + other.width) * 0.4f &&
               fabs(y - other.y) < (height + other.height) * 0.4f;
    }

    // 高さを考慮した衝突判定 (3D)
    bool overlaps3D(const Entity& other) const {
        if (!overlaps2D(other)) return false;
        float myBottom = z;
        float myTop = z + depth;
        float otherBottom = other.z;
        float otherTop = other.z + other.depth;
        return myBottom < otherTop && myTop > otherBottom;
    }

    // このエンティティが他のエンティティの上にいるか
    bool isAbove(const Entity& other) const {
        return overlaps2D(other) && z >= other.z + other.depth * 0.8f;
    }
};
