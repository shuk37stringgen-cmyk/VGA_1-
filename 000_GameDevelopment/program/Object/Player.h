#pragma once
#include "DxLib.h"
#include <string>
#include <cmath>
#include "../Sound/SoundManager.h"

class Player {
public:
    // 物理・座標関連
    float x, y, vx, vy, accel, friction, shake;
    int m_w;
    int m_h;

    // ステータス関連
    float m_hp;             // 現在のHP
    float m_maxHp;          // 最大HP
    bool m_isInvincible;    // 無敵時間フラグ
    int m_invincibleTimer;  // 無敵タイマー
    bool m_isdead;          // 死亡フラグ

    // 各種スイッチ・状態
    bool m_islightswitch;
    bool m_armswitch;
    bool m_buster;
    bool m_isBubbling;
    bool m_isLeft;

    // 画像ハンドル
    int m_imageLeft;        // 左向き画像用
    int m_imageRight;       // 右向き画像用
    int m_lightimage;
    int m_armimageLeft;
    int m_armimageRight;
    int m_bubbleimage;

    // UI画像ハンドル
    int m_uiBtnSpace;
    int m_uiBtnG;
    int m_uiBtnShift;
    int m_uiBtnUp;
    int m_uiBtnDown;
    int m_uiBtnLeft;
    int m_uiBtnRight;
    int m_playeruiimage;

    // 設定値
    float m_busterSpeed;

    // バブルエフェクト関連
    int bableimage;
    int bableframewidth = 70;
    int bableframeheight = 70;
    int anime_frame = 10;
    int now_animation_frame = 0;
    int anime_time = 0;
    int anime_frame_time = 10;

    // 水流エフェクト関連
    int namiimage;
    int namiframewidth = 200;
    int namiframeheight = 200;
    int namianime_frame = 10;
    int naminow_animation_frame = 0;
    int namianime_time = 0;
    int namianime_frame_time = 5;

public:
    Player();
    ~Player(); // 解放処理用
    void Initilize();
    void Update();
    void Draw(float camX, float camY);
    void OnCatch();
    void Heal(float amount);
    void ApplyDamage(float damage);
};