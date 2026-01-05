#pragma once

#include <TrussC.h>
#include "Entity.h"
#include "Player.h"
#include "Goomba.h"
#include "Block.h"
#include "Mushroom.h"
#include "Hole.h"

using namespace std;
using namespace tc;

// =============================================================================
// ゲームクラス
// =============================================================================
class tcApp : public App {
public:
    void setup() override;
    void update() override;
    void draw() override;
    void keyPressed(int key) override;
    void keyReleased(int key) override;

    void resetGame();
    void spawnMushroom(float x, float y, float z);

    // ゲームオブジェクト
    Player player;
    vector<Goomba> goombas;
    vector<QuestionBlock> blocks;
    vector<Mushroom> mushrooms;
    vector<Hole> holes;

    // ゲーム状態
    int score;
    int lives;

    void mousePressed(Vec2 pos, int button) override;
    void mouseReleased(Vec2 pos, int button) override;
    void mouseMoved(Vec2 pos) override;
    void mouseDragged(Vec2 pos, int button) override;
    void mouseScrolled(Vec2 delta) override;

    void windowResized(int width, int height) override;
    void filesDropped(const vector<string>& files) override;
    void exit() override;
};
