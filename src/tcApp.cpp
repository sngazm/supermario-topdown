#include "tcApp.h"

void tcApp::setup() {
    setWindowSize(800, 450);
    setWindowTitle("真上マリオ");

    resetGame();
}

void tcApp::resetGame() {
    // 道のパラメータ (マリオと同じ幅)
    float roadY = 225;
    float roadHeight = 40;  // マリオの幅と同じ

    // プレイヤー初期化 (道の中央)
    player = Player(80, roadY);

    // クリボー配置 (道の上)
    goombas.clear();
    goombas.push_back(Goomba(500, roadY));
    goombas.push_back(Goomba(700, roadY));

    // ブロック配置 (道の上)
    blocks.clear();
    blocks.push_back(QuestionBlock(250, roadY));
    blocks.push_back(QuestionBlock(400, roadY));

    // 穴配置 (道の中に穴)
    holes.clear();
    holes.push_back(Hole(550, roadY - roadHeight/2, 60, roadHeight));

    // アイテムクリア
    mushrooms.clear();

    // ゲーム状態
    score = 0;
    lives = 3;
}

void tcApp::spawnMushroom(float x, float y, float z) {
    mushrooms.push_back(Mushroom(x, y, z));
}

void tcApp::update() {
    // プレイヤー更新
    player.update();

    // 穴の上にいるかチェック (影描画用)
    player.overHole = false;
    for (auto& hole : holes) {
        if (hole.contains(player.x, player.y)) {
            player.overHole = true;
            break;
        }
    }

    // 穴に落ちたかチェック (ジャンプ中でなければ)
    if (!player.isJumping && !player.isFalling && player.z == 0) {
        for (auto& hole : holes) {
            if (hole.contains(player.x, player.y)) {
                player.startFalling();
                lives--;
                break;
            }
        }
    }

    // 穴落下後のリセット
    if (player.needsReset()) {
        if (lives > 0) {
            player = Player(80, 225);  // 道の中央に復活
        } else {
            resetGame();
        }
    }

    // クリボー更新
    for (auto& goomba : goombas) {
        goomba.update();
    }

    // 敵との衝突判定
    for (auto& goomba : goombas) {
        if (!goomba.alive || goomba.squashed) continue;

        // X座標が近いか判定
        float dx = fabs(player.x - goomba.x);
        if (dx < (player.width + goomba.width) * 0.4f) {
            // プレイヤーが上から落下中 (十分な高さから + 落下中)
            if (player.isJumping && player.vz < 0 && player.z > goomba.depth * 0.8f) {
                goomba.stomp();
                player.bounce();
                score += 100;
            }
            // 地面にいる or 低い位置でぶつかった場合はミス
            else if (player.z < goomba.depth * 0.5f) {
                player.startFalling();
                lives--;
            }
        }
    }

    // ブロック更新と衝突判定
    for (auto& block : blocks) {
        block.update();

        float dx = fabs(player.x - block.x);
        bool xOverlap = dx < (player.width + block.width) * 0.4f;

        if (xOverlap) {
            // プレイヤーがブロックの上に乗る判定
            if (player.isJumping && player.vz < 0) {
                float blockTop = block.z + block.depth;
                // 落下中にブロックの上面に到達
                if (player.z <= blockTop && player.z > blockTop - 10) {
                    player.landOnBlock(block.z, block.depth);
                }
            }

            // プレイヤーがブロックの下から頭突き
            if (player.isJumping && player.vz > 0) {
                float playerTop = player.z + player.depth;
                if (playerTop > block.z - 5 && playerTop < block.z + 15) {
                    if (block.hit()) {
                        spawnMushroom(block.x, block.y, block.z);
                        score += 50;
                    }
                    player.vz = -player.vz * 0.3f;  // 跳ね返り
                }
            }
        }

        // ブロックの上に乗っている状態でブロックから外れたら落下
        if (player.z > 0 && !player.isJumping) {
            bool onAnyBlock = false;
            for (auto& b : blocks) {
                float d = fabs(player.x - b.x);
                if (d < (player.width + b.width) * 0.4f) {
                    onAnyBlock = true;
                    break;
                }
            }
            if (!onAnyBlock) {
                player.isJumping = true;
                player.vz = 0;  // 落下開始
            }
        }
    }

    // キノコ更新
    for (auto& mushroom : mushrooms) {
        mushroom.update();

        // プレイヤーとの衝突
        if (mushroom.alive && player.overlaps3D(mushroom)) {
            mushroom.collect();
            score += 1000;
            player.isPoweredUp = true;  // パワーアップ
        }
    }

    // 死んだ敵を削除
    goombas.erase(
        remove_if(goombas.begin(), goombas.end(), [](const Goomba& g) { return !g.alive; }),
        goombas.end()
    );

    // 消えたアイテムを削除
    mushrooms.erase(
        remove_if(mushrooms.begin(), mushrooms.end(), [](const Mushroom& m) { return !m.alive; }),
        mushrooms.end()
    );
}

void tcApp::draw() {
    // 背景 (青空)
    clear(0.4f, 0.7f, 1.0f);

    // 道 (画面中央を横に走る一本道、マリオと同じ幅)
    float roadY = 225;
    float roadHeight = 40;

    // 道の本体 (茶色)
    setColor(0.6f, 0.4f, 0.2f);
    drawRect(0, roadY - roadHeight/2, 800, roadHeight);

    // 穴を描画 (空と同じ色)
    for (auto& hole : holes) {
        setColor(0.4f, 0.7f, 1.0f);
        drawRect(hole.x, hole.y, hole.width, hole.height);
    }

    // クリボー
    for (auto& goomba : goombas) {
        goomba.draw();
    }

    // プレイヤーがブロックの上にいるか判定
    bool playerAboveBlock = false;
    for (auto& block : blocks) {
        if (fabs(player.x - block.x) < block.width * 0.6f && player.z > block.depth * 0.5f) {
            playerAboveBlock = true;
            break;
        }
    }

    // プレイヤーがブロックより下にいる場合は先に描画
    if (!playerAboveBlock) {
        player.draw();
    }

    // ブロック (黄色のみ)
    for (auto& block : blocks) {
        if (block.hasItem) {
            setColor(1.0f, 0.85f, 0.2f);
        } else {
            setColor(0.5f, 0.4f, 0.2f);
        }
        drawRect(block.x - block.width/2, block.y - block.height/2, block.width, block.height);
    }

    // キノコ (ブロックから出てくるので前面に)
    for (auto& mushroom : mushrooms) {
        mushroom.draw();
    }

    // プレイヤーがブロックの上にいる場合はブロックの後に描画 (前面)
    if (playerAboveBlock) {
        player.draw();
    }

    // UI
    setColor(1, 1, 1);
    drawBitmapString("SCORE: " + to_string(score), 20, 20);
    drawBitmapString("LIVES: " + to_string(lives), 20, 40);

    // 操作説明
    setColor(0, 0, 0, 0.7f);
    drawBitmapString("Left/Right: Move / Space: Jump / R: Reset", 20, 430);
}

void tcApp::keyPressed(int key) {
    if (key == KEY_LEFT)  player.inputLeft = true;
    if (key == KEY_RIGHT) player.inputRight = true;
    // 上下キーは無効 (一本道なので)
    if (key == KEY_SPACE) player.jump();

    // リセット
    if (key == 'R' || key == 'r') resetGame();
}

void tcApp::keyReleased(int key) {
    if (key == KEY_LEFT)  player.inputLeft = false;
    if (key == KEY_RIGHT) player.inputRight = false;
}

void tcApp::mousePressed(Vec2 pos, int button) {}
void tcApp::mouseReleased(Vec2 pos, int button) {}
void tcApp::mouseMoved(Vec2 pos) {}
void tcApp::mouseDragged(Vec2 pos, int button) {}
void tcApp::mouseScrolled(Vec2 delta) {}

void tcApp::windowResized(int width, int height) {}
void tcApp::filesDropped(const vector<string>& files) {}
void tcApp::exit() {}
