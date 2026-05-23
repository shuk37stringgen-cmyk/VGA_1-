#include "Debris.h"
#include <cmath>

Debris::Debris(float x, float y, float speed, DebrisType type, unsigned int color)
    : x(x), y(y), speed(speed), type(type), color(color), isDead(false)
{
    // リソースの読み込み
    m_LargeDebrisHandle = LoadGraph("resource/graphics/ObjectImage/EnergyCoreBig.png");
    m_MediumDebrisHandle = LoadGraph("resource/graphics/ObjectImage/EnergyCore.png");
    m_SmallDebrisHandle = LoadGraph("resource/graphics/ObjectImage/EnergyCoreMini.png");
}

Debris::~Debris() {
    
    DeleteGraph(m_LargeDebrisHandle);
    DeleteGraph(m_MediumDebrisHandle);
    DeleteGraph(m_SmallDebrisHandle);
}

void Debris::Update() {
    // ぷかぷか漂う動き
    x += sinf(GetNowCount() * 0.002f + x) * 0.5f;
    y += cosf(GetNowCount() * 0.002f + y) * 0.3f;

    // マップ外ループ（4096pxの範囲 + マージン100px）
    if (x < -100)  x = 4196;
    if (x > 4196)  x = -100;
    if (y < -100)  y = 4196;
    if (y > 4196)  y = -100;
}

// --- LargeDebris ---
void LargeDebris::Draw(float camX, float camY) {
    if (isDead) return;
    int sx = static_cast<int>(x - camX);
    int sy = static_cast<int>(y - camY);

    DrawGraph(sx - 40, sy - 40, m_LargeDebrisHandle, TRUE);
}

// --- MediumDebris ---
void MediumDebris::Draw(float camX, float camY) {
    if (isDead) return;
    int sx = static_cast<int>(x - camX);
    int sy = static_cast<int>(y - camY);

    DrawGraph(sx - 30, sy - 30, m_MediumDebrisHandle, TRUE);
}

// --- SmallDebris ---
void SmallDebris::Draw(float camX, float camY) {
    if (isDead) return;
    int sx = static_cast<int>(x - camX);
    int sy = static_cast<int>(y - camY);

    DrawGraph(sx - 20, sy - 20, m_SmallDebrisHandle, TRUE);
}