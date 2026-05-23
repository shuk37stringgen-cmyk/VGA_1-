#include "gm_main.h"
#include "Object/Player.h"
#include "Object/Enemy.h"
#include <math.h>
#include <time.h>
#include <dxe.h>
#include <memory>

static Player g_player;
static std::vector<std::shared_ptr<Enemy>> g_enemies;
static std::vector<std::shared_ptr<Debris>> g_debris;
static int g_score;
static bool g_isMothership;

// 背景とカメラ
static int g_backImg = -1;
static float g_camX = 0, g_camY = 0;
const int MAP_SIZE = 4096; // 画像のサイズに合わせる

void ResetFishes() {
    g_enemies.clear();
    unsigned int color = GetColor(0, 220, 200);
    for (int i = 0; i < 40; i++) {
        // 敵を散らす
		float sx = g_player.x + (float)(rand() % 2000 - 1000);
		float sy = g_player.y + (float)(rand() % 2000 - 1000);

        auto f = std::make_shared<LargeFish>(
            sx,
			sy,

            /*(float)(rand() % (MAP_SIZE - 200) + 100),
            (float)(rand() % (MAP_SIZE - 200) + 100),*/

            1.0f, EnemyType::Large, color
        );
        g_enemies.push_back(f);
    }
}

void ResetDebris() {
    g_debris.clear();
    unsigned int color = GetColor(0, 220, 200);
    for (int i = 0; i < 40; i++) {
        // 敵を散らす
        float sx = g_player.x + (float)(rand() % 2000 - 1000);
        float sy = g_player.y + (float)(rand() % 2000 - 1000);

        auto f = std::make_shared<LargeDebris>(
            sx,
            sy,

            /*(float)(rand() % (MAP_SIZE - 200) + 100),
            (float)(rand() % (MAP_SIZE - 200) + 100),*/

            1.0f, DebrisType::Large, color
        );
        g_debris.push_back(f);
    }
}


void gameStart() {
    srand((unsigned int)time(0));
    g_score = 0;
    g_isMothership = false;

    // 画像読み込み 
    g_backImg = LoadGraph("BackImage.png");

    // プレイヤーを真ん中に配置
    g_player.x = MAP_SIZE / 2.0f;
    g_player.y = MAP_SIZE / 2.0f;

    ResetFishes();
}

void gameMain(float delta_time) {
    if (g_isMothership) {
        DrawBox(0, 0, 1280,720, GetColor(20, 20, 30), TRUE);
        if (CheckHitKey(KEY_INPUT_O)) g_isMothership = false;
    }
    else {
        //  プレイヤー
        g_player.Update();

        // 真ん中に来るように
        g_camX = g_player.x - 960;
        g_camY = g_player.y - 540;

        // カメラが動きすぎんように
        if (g_camX < 0) g_camX = 0;
        if (g_camY < 0) g_camY = 0;
        if (g_camX > MAP_SIZE - 1280) g_camX = (float)(MAP_SIZE - 1280);
        if (g_camY > MAP_SIZE - 720)  g_camY = (float)(MAP_SIZE - 720);

        // カメラ座標の分だけ「マイナス」方向にずらして描くことで、自分が進んでいる感が出る
        DrawGraph(0 - (int)g_camX, 0 - (int)g_camY, g_backImg, FALSE);

        // 敵の更新ｑ
        for (auto& e : g_enemies) {
            e->Update();
            // 敵もカメラ座標を引いた「画面上の位置」に描画
            float sx = e->x - g_camX;
            float sy = e->y - g_camY;

            if (!e->isDead) {
                // 画面内にいるときだけ描画
                if (sx > -50 && sx < 1330 && sy > -50 && sy < 770) {
                    DrawCircle((int)sx, (int)sy, 20, e->color, TRUE);
                }

                // 当たり判定
                float dx = g_player.x - e->x, dy = g_player.y - e->y;
                if (sqrtf(dx * dx + dy * dy) < 45.0f) {
                    g_score++; e->isDead = true; g_player.OnCatch();
                    e->x = (float)(rand() % MAP_SIZE); e->y = (float)(rand() % MAP_SIZE); e->isDead = false;
                }
            }
        }

        //  プレイヤーの描画
        g_player.Draw(g_camX, g_camY);
        

        // UI
        DrawFormatString(20, 20, -1, "POS: X:%.0f Y:%.0f  SCORE:%d", g_player.x, g_player.y, g_score);
        if (CheckHitKey(KEY_INPUT_M)) g_isMothership = true;
    }
}

void gameEnd() {
    // リソース解放など
}