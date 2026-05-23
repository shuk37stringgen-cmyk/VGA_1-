#pragma once
#include "DxLib.h"
#include "../Scene/Scene.h" 

class Debris
{
public:
    float x, y;
    float speed;
    bool isDead;
    unsigned int color;
    DebrisType type;

    // 画像ハンドル
    int m_LargeDebrisHandle;
    int m_MediumDebrisHandle;
    int m_SmallDebrisHandle;

    Debris(float x, float y, float speed, DebrisType type, unsigned int color);
    virtual ~Debris(); // デストラクタでハンドルを解放できるように virtual 指定

    virtual void Update();
    virtual void Draw(float camX, float camY) = 0;
    virtual float GetRecoveryAmount() = 0;
};

class LargeDebris : public Debris {
public:
    using Debris::Debris;
    void Draw(float camX, float camY) override;
    float GetRecoveryAmount() override { return 100.0f; } // 大は100回復
};

class MediumDebris : public Debris {
public:
    using Debris::Debris;
    void Draw(float camX, float camY) override;
    float GetRecoveryAmount() override { return 50.0f; }  // 中は50回復
};

class SmallDebris : public Debris {
public:
    using Debris::Debris;
    void Draw(float camX, float camY) override;
    float GetRecoveryAmount() override { return 20.0f; }  // 小は20回復
};