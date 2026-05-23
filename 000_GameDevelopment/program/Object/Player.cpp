#include "Player.h"

Player::Player() {
    x = 2048.0f;
    y = 2048.0f;
    vx = 0; vy = 0;
    m_h = 0; m_w = 0;
    accel = 0.15f;
    friction = 0.92f;
    m_isLeft = true;
    m_armswitch = false;
    m_islightswitch = false;
    m_isBubbling = false;
    m_buster = false;
    m_maxHp = 500.0f;
    m_hp = m_maxHp;
    m_isInvincible = false;
    m_invincibleTimer = 0;
    m_isdead = false;

    // ハンドル初期化
    m_playeruiimage = -1;
    bableimage = -1;
    namiimage = -1;
}

Player::~Player() {
    // リソース解放
    DeleteGraph(m_imageLeft);     DeleteGraph(m_imageRight);
    DeleteGraph(m_lightimage);    DeleteGraph(m_armimageLeft);
    DeleteGraph(m_armimageRight); DeleteGraph(m_playeruiimage);
    DeleteGraph(m_uiBtnSpace);    DeleteGraph(m_uiBtnG);
    DeleteGraph(m_uiBtnShift);    DeleteGraph(m_uiBtnUp);
    DeleteGraph(m_uiBtnDown);     DeleteGraph(m_uiBtnLeft);
    DeleteGraph(m_uiBtnRight);
    DeleteGraph(bableimage);      DeleteGraph(namiimage);
}

void Player::Initilize() {
    m_imageLeft = LoadGraph("resource/graphics/ObjectImage/PlayerImage2.png");
    m_imageRight = LoadGraph("resource/graphics/ObjectImage/PlayerImage3.png");
    bableimage = LoadGraph("resource/graphics/Effect/Bable_3D.png");
    namiimage = LoadGraph("resource/graphics/Effect/Suirixyuu.png");
    m_lightimage = LoadGraph("resource/graphics/ObjectImage/LighatScaercle.png");
    m_armimageLeft = LoadGraph("resource/graphics/ObjectImage/PlayerGetImage1.png");
    m_armimageRight = LoadGraph("resource/graphics/ObjectImage/PlayerGetImage2.png");
    m_playeruiimage = LoadGraph("resource/graphics/UIimage/GameImage.png");

    m_uiBtnSpace = LoadGraph("resource/graphics/UIimage/Ui_Space.png");
    m_uiBtnG = LoadGraph("resource/graphics/UIimage/Ui_G.png");
    m_uiBtnShift = LoadGraph("resource/graphics/UIimage/UiShi.png");
    m_uiBtnDown = LoadGraph("resource/graphics/UIimage/ButtonImageDown.png");
    m_uiBtnUp = LoadGraph("resource/graphics/UIimage/ButtonImageUP.png");
    m_uiBtnLeft = LoadGraph("resource/graphics/UIimage/ButtonImageL.png");
    m_uiBtnRight = LoadGraph("resource/graphics/UIimage/ButtonImageR.png");

    GetGraphSize(m_imageLeft, &m_w, &m_h);
}

void Player::Update() {
    int padInput = GetJoypadInputState(DX_INPUT_PAD1);
    int stickX, stickY;
    GetJoypadAnalogInput(&stickX, &stickY, DX_INPUT_PAD1);
    const int DEADZONE = 400;

    float currentAccel = accel;
    m_isBubbling = false;
    m_buster = false;

    // ブースト
    if (CheckHitKey(KEY_INPUT_DOWN) || (padInput & PAD_INPUT_2)) {
        currentAccel *= 2.0f;
        m_buster = true;
        m_hp -= 0.080f; // 元の数値維持
    }

    // 上下
    if (CheckHitKey(KEY_INPUT_W) || stickY < -DEADZONE || (padInput & PAD_INPUT_UP)) {
        vy -= currentAccel * 0.5f;
    }
    else if (CheckHitKey(KEY_INPUT_S) || stickY > DEADZONE || (padInput & PAD_INPUT_DOWN)) {
        vy += currentAccel * 1.5f;
        m_isBubbling = true;
        anime_time++;
        if (anime_time % anime_frame_time == 0) {
            now_animation_frame = (now_animation_frame + 1) % anime_frame;
        }
    }

    // 左右
    bool isMovingHorizontal = false;
    if (CheckHitKey(KEY_INPUT_A) || stickX < -DEADZONE || (padInput & PAD_INPUT_LEFT)) {
        vx -= currentAccel;
        m_isLeft = true;
        isMovingHorizontal = true;
    }
    else if (CheckHitKey(KEY_INPUT_D) || stickX > DEADZONE || (padInput & PAD_INPUT_RIGHT)) {
        vx += currentAccel;
        m_isLeft = false;
        isMovingHorizontal = true;
    }

    if (isMovingHorizontal) {
        namianime_time++;
        if (namianime_time % namianime_frame_time == 0) {
            naminow_animation_frame = (naminow_animation_frame + 1) % namianime_frame;
        }
    }

    // ライト・アーム
    m_islightswitch = (CheckHitKey(KEY_INPUT_SPACE) || (padInput & PAD_INPUT_5));
    m_armswitch = (CheckHitKey(KEY_INPUT_G) || CheckHitKey(KEY_INPUT_RIGHT) || (padInput & PAD_INPUT_6));

    if (m_islightswitch) m_hp -= 0.005f; // 元の数値維持
    if (m_armswitch) m_hp -= 2.0f;      // 元の数値維持

    // 物理移動
    vx *= friction;
    vy *= friction;
    x += vx;
    y += vy;
    vy += 0.020f; // 重力
    y += sinf(GetNowCount() * 0.002f) * 0.300f; // 浮遊

    // 壁判定
    if (x < 50) { x = 50; vx = 0; }
    if (x > 4046) { x = 4046; vx = 0; }
    if (y < 50) { y = 50; vy = 0; }
    if (y > 4046) { y = 4046; vy = 0; }

    // 深度ダメージ
    if (y > 1000.0f) {
        float depthRatio = (y - 1000.0f) / 3000.0f;
        m_hp -= depthRatio * 0.05f;
    }

    // 無敵
    if (m_isInvincible) {
        m_invincibleTimer--;
        if (m_invincibleTimer <= 0) m_isInvincible = false;
    }

    // 死亡判定
    if (m_hp <= 0) {
        m_hp = 0;
        m_isdead = true;
    }
}

void Player::Draw(float camX, float camY) {
    int padInput = GetJoypadInputState(DX_INPUT_PAD1);
    int stickX, stickY;
    GetJoypadAnalogInput(&stickX, &stickY, DX_INPUT_PAD1);
    const int DEADZONE = 400;

    int sx = (int)(x - camX);
    int sy = (int)(y - camY);
    float angle = vx * 0.05f;

    // UI
    DrawGraph(0, 0, m_playeruiimage, TRUE);

    // ライト
    if (m_islightswitch && m_lightimage != -1) {
        DrawRotaGraph(sx + 10, sy + 30, 1.0, angle, m_lightimage, TRUE, FALSE);
    }

    // 本体
    if (m_armswitch) {
        int armImg = m_isLeft ? m_armimageLeft : m_armimageRight;
        if (armImg != -1) DrawRotaGraph(sx, sy, 1.0, angle, armImg, TRUE, FALSE);
    }
    else {
        int targetImg = m_isLeft ? m_imageLeft : m_imageRight;
        if (targetImg != -1) DrawRotaGraph(sx, sy, 1.0, angle, targetImg, TRUE, FALSE);
    }

    // 泡
    if (m_isBubbling && bableimage != -1) {
        DrawRectGraph(sx - (bableframewidth / 2), sy - 130,
            now_animation_frame * bableframewidth, 0,
            bableframewidth, bableframeheight, bableimage, TRUE, FALSE);
    }

    // 水流
    if (namiimage != -1) {
        if (CheckHitKey(KEY_INPUT_A) || stickX < -DEADZONE || (padInput & PAD_INPUT_LEFT)) {
            DrawRectGraph(sx + 40, sy - 110, naminow_animation_frame * namiframewidth, 0,
                namiframewidth, namiframeheight, namiimage, TRUE, FALSE);
        }
        else if (CheckHitKey(KEY_INPUT_D) || stickX > DEADZONE || (padInput & PAD_INPUT_RIGHT)) {
            DrawRectRotaGraph(sx - 140, sy - 10, naminow_animation_frame * namiframewidth, 0,
                namiframewidth, namiframeheight, 1.0, 0.0, namiimage, TRUE, TRUE);
        }
    }

    // エネルギーゲージ
    int barWidth = 400, barHeight = 20;
    int barX = (1280 - barWidth) / 2, barY = 650;
    DrawBox(barX - 5, barY - 5, barX + barWidth + 5, barY + barHeight + 5, GetColor(30, 30, 30), TRUE);
    float hpRate = m_hp / m_maxHp;
    unsigned int hpColor = (hpRate < 0.3f) ? GetColor(255, 50, 50) : GetColor(100, 255, 200);
    DrawBox(barX, barY, barX + (int)(barWidth * hpRate), barY + barHeight, hpColor, TRUE);
    DrawString(barX + (barWidth / 2) - 60, barY - 25, "ENERGY SYSTEM", GetColor(200, 255, 255));

    // ボタンUI
    auto DrawUI = [&](bool condition, int handle) {
        if (condition) SetDrawBright(100, 100, 100);
        DrawGraph(0, 0, handle, TRUE);
        SetDrawBright(255, 255, 255);
        };

    DrawUI(CheckHitKey(KEY_INPUT_W) || stickY < -DEADZONE || (padInput & PAD_INPUT_UP), m_uiBtnUp);
    DrawUI(CheckHitKey(KEY_INPUT_S) || stickY > DEADZONE || (padInput & PAD_INPUT_DOWN), m_uiBtnDown);
    DrawUI(CheckHitKey(KEY_INPUT_A) || stickX < -DEADZONE || (padInput & PAD_INPUT_LEFT), m_uiBtnRight);
    DrawUI(CheckHitKey(KEY_INPUT_D) || stickX > DEADZONE || (padInput & PAD_INPUT_RIGHT), m_uiBtnLeft);
    DrawUI(m_buster, m_uiBtnShift);
    DrawUI(m_islightswitch, m_uiBtnSpace);
    DrawUI(m_armswitch, m_uiBtnG);
}

void Player::Heal(float amount) {
    m_hp += amount;
    if (m_hp > m_maxHp) m_hp = m_maxHp;
}

void Player::ApplyDamage(float damage) {
    if (m_isInvincible) return;
    m_hp -= damage;
    m_isInvincible = true;
    m_invincibleTimer = 60;
    StartJoypadVibration(DX_INPUT_PAD1, 800, 200);
}

void Player::OnCatch() {
    StartJoypadVibration(DX_INPUT_PAD1, 500, 100);
    auto sound = SoundManager::GetInstance();
    sound->PlaySE(sound->GetSE_Select());
}