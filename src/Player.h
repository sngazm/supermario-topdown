#pragma once

#include "Entity.h"

// =============================================================================
// プレイヤー (マリオ)
// =============================================================================
struct Player : Entity {
    bool isJumping;
    bool isFalling;  // 穴に落ちている状態
    float fallScale; // 落下時の縮小率
    float moveSpeed;
    int facingDir;   // 向き: 1=右, -1=左
    bool isPoweredUp; // パワーアップ状態（キノコ取得後）

    // 入力状態
    bool inputLeft, inputRight, inputUp, inputDown;

    // 穴の上にいるかどうか (影描画用)
    bool overHole;

    Player(float x_ = 100, float y_ = 200)
        : Entity(x_, y_, 30, 30, 30)
        , isJumping(false), isFalling(false), fallScale(1.0f)
        , moveSpeed(4.0f), facingDir(1), isPoweredUp(false)
        , inputLeft(false), inputRight(false), inputUp(false), inputDown(false)
        , overHole(false) {}

    void update() override {
        if (isFalling) {
            fallScale *= 0.92f;
            z -= 5;
            return;
        }

        // 移動と向きの更新
        if (inputLeft) {
            x -= moveSpeed;
            facingDir = -1;
        }
        if (inputRight) {
            x += moveSpeed;
            facingDir = 1;
        }

        // ジャンプ物理
        if (isJumping) {
            z += vz;
            vz -= 0.8f;  // 重力
            if (z <= 0) {
                z = 0;
                vz = 0;
                isJumping = false;
            }
        }
    }

    // ブロックに乗っている時の処理
    void landOnBlock(float blockZ, float blockDepth) {
        z = blockZ + blockDepth;
        vz = 0;
        isJumping = false;
    }

    void jump() {
        if (!isJumping && !isFalling) {
            isJumping = true;
            vz = 12.0f;
        }
    }

    void bounce() {
        // 敵を踏んだ時の跳ね返り
        vz = 8.0f;
        isJumping = true;
    }

    void startFalling() {
        isFalling = true;
        fallScale = 1.0f;
    }

    void draw() override {
        float sizeMultiplier = isPoweredUp ? 1.3f : 1.0f;
        float displaySize = (width + z * 0.3f) * fallScale * sizeMultiplier;
        if (displaySize < 0) displaySize = 0;

        // 影 (穴の上でなければ描画、マリオの直下に)
        if (!overHole && !isFalling) {
            float shadowSize = width * 0.4f * fallScale * sizeMultiplier;
            if (shadowSize > 0) {
                setColor(0, 0, 0, 0.3f);
                drawCircle(x, y, shadowSize);
            }
        }

        // 本体 (真上から見た形 - シンプルな円)
        setColor(1.0f, 0.2f, 0.1f);  // 赤
        drawCircle(x, y, displaySize * 0.5f);

        // 帽子のつば (進行方向を向く、白色)
        setColor(1.0f, 1.0f, 1.0f);
        float brimOffset = displaySize * 0.25f * facingDir;
        drawCircle(x + brimOffset, y, displaySize * 0.25f);
    }

    bool needsReset() const {
        return isFalling && fallScale < 0.01f;
    }
};
