#pragma once
#include "DxLib.h"
#include "../Scene/Scene.h"

class Enemy {
public:
    float x, y, speed;
    bool isDead;
    unsigned int color;
    EnemyType type;

    // --- ランダム移動用 ---
    float angle;           // 進む方向（ラジアン）
    int changeDirTimer;    // 方向転換までのカウントダウン

    // 画像ハンドル
    int m_bigFishHandle;
    int m_mediumMolluskHandle;
    int m_smallPlanktonHandle;

    // アニメーション設定（LargeFish）
    int bigfishframewidth = 300;
    int bigfishframeheight = 110;
    int bigfishanime_frame = 3;
    int bigfishnow_animation_frame = 0;
    int bigfishanime_time = 0;
    int bigfishanime_frame_time = 200;

    // アニメーション設定（MediumMollusk）
    int medmolluskframewidth = 100;
    int medmolluskframeheight = 100;
    int medmolluskanime_frame = 5;
    int medmollusknow_animation_frame = 0;
    int medmolluskanime_time = 0;
    int medmolluskanime_frame_time = 130;

    // アニメーション設定（SmallPlankton）
    int miniframewidth = 60;
    int miniframeheight = 60;
    int minianime_frame = 2;
    int mininow_animation_frame = 0;
    int minianime_time = 0;
    int minianime_frame_time = 10;

    Enemy(float x, float y, float speed, EnemyType type, unsigned int color);
    virtual ~Enemy(); // リソース解放のため virtual 指定

    virtual void Update();
    virtual void Draw(float camX, float camY) = 0;

protected:
    void WrapPosition();
};

class LargeFish : public Enemy {
public:
    using Enemy::Enemy;
    void Update() override;
    void Draw(float camX, float camY) override;
};

class MediumMollusk : public Enemy {
public:
    using Enemy::Enemy;
    void Update() override;
    void Draw(float camX, float camY) override;
};

class SmallPlankton : public Enemy {
public:
    using Enemy::Enemy;
    void Update() override;
    void Draw(float camX, float camY) override;
};