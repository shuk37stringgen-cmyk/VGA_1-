#include "Enemy.h"
#include <cmath>

Enemy::Enemy(float x, float y, float speed, EnemyType type, unsigned int color)
    : x(x), y(y), speed(speed), type(type), color(color), isDead(false)
{
    // リソースの読み込み
    m_bigFishHandle = LoadGraph("resource/graphics/ObjectImage/BigFishImage.png");
    m_mediumMolluskHandle = LoadGraph("resource/graphics/ObjectImage/OkutaImage.png");
    m_smallPlanktonHandle = LoadGraph("resource/graphics/ObjectImage/MiniImage.png");

    // 初期方向とタイマーのランダム設定
    angle = static_cast<float>(GetRand(628)) / 100.0f;
    changeDirTimer = GetRand(100) + 60;
}

Enemy::~Enemy() {
    // グラフィックハンドルの解放
    DeleteGraph(m_bigFishHandle);
    DeleteGraph(m_mediumMolluskHandle);
    DeleteGraph(m_smallPlanktonHandle);
}

void Enemy::WrapPosition() {
    // マップループ処理
    if (x < -200) x = 4096;
    if (x > 4096 + 200) x = -100;
    if (y < -200) y = 4096;
    if (y > 4096 + 200) y = -100;
}

void Enemy::Update() {
    WrapPosition();
}

// --- LargeFish 挙動 ---
void LargeFish::Update() {
    bigfishanime_time++;
    if (bigfishanime_time % bigfishanime_frame_time == 0) {
        bigfishnow_animation_frame = (bigfishnow_animation_frame + 1) % bigfishanime_frame;
    }

    changeDirTimer--;
    if (changeDirTimer <= 0) {
        angle = static_cast<float>(GetRand(628)) / 100.0f;
        changeDirTimer = GetRand(200) + 120;
    }

    x += cosf(angle) * speed;
    y += sinf(angle) * speed;
    WrapPosition();
}

void LargeFish::Draw(float camX, float camY) {
    if (isDead) return;
    int sx = static_cast<int>(x - camX);
    int sy = static_cast<int>(y - camY);

    // 右に進んでいる（cos > 0）なら反転させる
    int turnFlag = (cosf(angle) > 0) ? TRUE : FALSE;

    DrawRectGraph(sx - 150, sy - 55,
        bigfishnow_animation_frame * bigfishframewidth, 0,
        bigfishframewidth, bigfishframeheight,
        m_bigFishHandle, TRUE, turnFlag);
}

// --- MediumMollusk 挙動 ---
void MediumMollusk::Update() {
    medmolluskanime_time++;
    if (medmolluskanime_time % medmolluskanime_frame_time == 0) {
        medmollusknow_animation_frame = (medmollusknow_animation_frame + 1) % medmolluskanime_frame;
    }

    changeDirTimer--;
    if (changeDirTimer <= 0) {
        angle = static_cast<float>(GetRand(628)) / 100.0f;
        changeDirTimer = GetRand(100) + 60;
    }

    x += cosf(angle) * speed;
    y += sinf(angle) * speed + cosf(GetNowCount() * 0.002f) * 0.5f;
    WrapPosition();
}

void MediumMollusk::Draw(float camX, float camY) {
    if (isDead) return;
    int sx = static_cast<int>(x - camX);
    int sy = static_cast<int>(y - camY);

    int turnFlag = (cosf(angle) > 0) ? TRUE : FALSE;

    DrawRectGraph(sx - 50, sy - 50,
        medmollusknow_animation_frame * medmolluskframewidth, 0,
        medmolluskframewidth, medmolluskframeheight,
        m_mediumMolluskHandle, TRUE, turnFlag);
}

// --- SmallPlankton 挙動 ---
void SmallPlankton::Update() {
    minianime_time++;
    if (minianime_time % minianime_frame_time == 0) {
        mininow_animation_frame = (mininow_animation_frame + 1) % minianime_frame;
    }

    changeDirTimer--;
    if (changeDirTimer <= 0) {
        angle = static_cast<float>(GetRand(628)) / 100.0f;
        changeDirTimer = GetRand(30) + 20;
    }

    x += cosf(angle) * (speed * 1.2f);
    y += sinf(angle) * (speed * 1.2f);
    x += sinf(GetNowCount() * 0.01f) * 0.3f;
    y += cosf(GetNowCount() * 0.01f) * 0.3f;
    WrapPosition();
}

void SmallPlankton::Draw(float camX, float camY) {
    if (isDead) return;
    int sx = static_cast<int>(x - camX);
    int sy = static_cast<int>(y - camY);

    int turnFlag = (cosf(angle) > 0) ? TRUE : FALSE;

    DrawRectGraph(sx - 30, sy - 30,
        mininow_animation_frame * miniframewidth, 0,
        miniframewidth, miniframeheight,
        m_smallPlanktonHandle, TRUE, turnFlag);
}