#include "DxLib.h"
#include <dxe.h>
#include "OceanScene.h"
#include <cmath>

OceanScene::OceanScene(std::shared_ptr<CollectionManager> cm)
    : colMgr(cm), m_camX(0), m_camY(0), m_backImage(-1), m_limitTimer(7200.0f), m_currentScore(0), m_startTimer(0), m_isSceneEnd(false) {
    SpawnEnemies();
    DebrisSpawn();
    player.Initilize();
}

SceneName OceanScene::Initilize() {
    m_backImage = LoadGraph("resource/graphics/backimage/Ocean.png");
    m_shiningEffectImage = LoadGraph("resource/graphics/Effect/spritesheet (11).png");
    auto sound = SoundManager::GetInstance();
    sound->StopBGM(sound->GetBGM_Title());


    if (!init) {
        m_screen = MakeScreen(1280, 720, TRUE);
        m_holeGraph = MakeScreen(1280, 720, TRUE);
        init = true;
    }
    return SceneName::Ocean;
}

void OceanScene::SpawnEnemies() {
    unsigned int colors[] = { GetColor(0, 200, 200), GetColor(0, 50, 150), GetColor(80, 0, 100) };
    for (int i = 0; i < 30; i++) enemies.push_back(std::make_shared<LargeFish>((float)(rand() % 4000), (float)(rand() % 4000), 0.5f, EnemyType::Large, colors[0]));
    for (int r = 0; r < 20; r++) enemies.push_back(std::make_shared<MediumMollusk>((float)(rand() % 4000), (float)(rand() % 4000), 0.5f, EnemyType::Medium, colors[1]));
    for (int g = 0; g < 15; g++) enemies.push_back(std::make_shared<SmallPlankton>((float)(rand() % 4000), (float)(rand() % 4000), 0.5f, EnemyType::Small, colors[2]));
}

void OceanScene::DebrisSpawn() {
    unsigned int colors[] = { GetColor(200, 200, 0), GetColor(100, 255, 100), GetColor(255, 100, 255) };
    for (int i = 0; i < 15; i++) debris.push_back(std::make_shared<SmallDebris>((float)(rand() % 4000), (float)(rand() % 4000), 0.5f, DebrisType::Small, colors[0]));
    for (int i = 0; i < 10; i++) debris.push_back(std::make_shared<MediumDebris>((float)(rand() % 4000), (float)(rand() % 4000), 0.5f, DebrisType::Medium, colors[1]));
    for (int i = 0; i < 5; i++) debris.push_back(std::make_shared<LargeDebris>((float)(rand() % 4000), (float)(rand() % 4000), 0.5f, DebrisType::Large, colors[2]));
}

SceneName OceanScene::Update() {

    //BGM再生
    auto sound = SoundManager::GetInstance();
    sound->PlayBGM(sound->GetBGM_Game()); // 管理クラスから流す

    int padInput = GetJoypadInputState(DX_INPUT_PAD1);
    int stickX, stickY;
    GetJoypadAnalogInput(&stickX, &stickY, DX_INPUT_PAD1);
    const int DEADZONE = 400;

    if (m_isSceneEnd) return SceneName::Result;
    if (m_limitTimer <= 0 || player.m_hp <= 0) {
        colMgr->UpdateScore(m_currentScore);
        m_isSceneEnd = true;

        return SceneName::Result;
    }

    if (m_startTimer >= 90) m_limitTimer -= 1.0f;
    player.Update();

    m_camX = fmaxf(0, fminf(player.x - 640, 4096 - 1280));
    m_camY = fmaxf(0, fminf(player.y - 360, 4096 - 720));

    // ----- 煌めきバブルアニメーション カウントアップ ----- 
    anime_time++;
    if (anime_time >= anime_frame_time) {
        now_animation_frame++;
        anime_time = 0; 
        if (now_animation_frame >= anime_frame) {
            now_animation_frame = 0;
        }
    }

    // 当たり判定処理
    for (auto& e : enemies) {
        if (e->isDead) continue;
        e->Update();
        float dx = player.x - e->x, dy = player.y - e->y;
        float dist = sqrtf(dx * dx + dy * dy);
        if (dist < 50.f) {
            player.ApplyDamage(1.5f);
            float angle = atan2f(dy, dx);
            player.vx = cosf(angle) * 8.0f; player.vy = sinf(angle) * 8.0f;
        }
        if (player.m_armswitch && dist < 120.f) {
            e->isDead = true;
            colMgr->Add(e->type);
            player.OnCatch();
            if (e->type == EnemyType::Large) m_currentScore += 500;
            else if (e->type == EnemyType::Medium) m_currentScore += 200;
            else m_currentScore += 100;
        }
    }
    for (auto& d : debris) {
        if (d->isDead) continue;
        float dist = sqrtf(powf(player.x - d->x, 2) + powf(player.y - d->y, 2));
        if (player.m_armswitch && dist < 60.f) {
            player.Heal(d->GetRecoveryAmount());
            d->isDead = true;
        }
    }

    // --- 描画処理 ---
    SetDrawScreen(DX_SCREEN_BACK);
    ClearDrawScreen();

    // 1. 背景
    DrawGraph(-(int)m_camX, -(int)m_camY, m_backImage, FALSE);

    // 2. 煌めきエフェクト描画（背景の上に重ねる）
    // スプライトシートの横幅を「画像の全体幅 / コマ数」で割り出し、現在のコマを表示
    int imgW, imgH;
    GetGraphSize(m_shiningEffectImage, &imgW, &imgH);
    int frameWidth = imgW / anime_frame;
    DrawRectGraph(0, 0, now_animation_frame * frameWidth, 0, frameWidth, imgH, m_shiningEffectImage, TRUE, FALSE);

    // 3. オブジェクト・プレイヤー
    for (auto& d : debris) if (!d->isDead) d->Draw(m_camX, m_camY);
    for (auto& e : enemies) if (!e->isDead) e->Draw(m_camX, m_camY);
    player.Draw(m_camX, m_camY);

    // 4. ライト演出 (L2対応)
    int sx = (int)(player.x - m_camX), sy = (int)(player.y - m_camY);
    float baseAngle = (player.m_isLeft) ? 3.14159f : 0.0f;
    if (CheckHitKey(KEY_INPUT_W) || stickY < -DEADZONE || (padInput & PAD_INPUT_UP)) baseAngle += (player.m_isLeft ? 0.4f : -0.4f);
    if (CheckHitKey(KEY_INPUT_S) || stickY > DEADZONE || (padInput & PAD_INPUT_DOWN)) baseAngle += (player.m_isLeft ? -0.4f : 0.4f);

    if (CheckHitKey(KEY_INPUT_SPACE) || (padInput & PAD_INPUT_5)) { // L2
        SetDrawScreen(m_screen); ClearDrawScreen();
        DrawBox(0, 0, 1280, 720, GetColor(255, 0, 0), TRUE);
        float range = 450.0f, width = 0.65f;
        float x2 = (float)sx + cosf(baseAngle - width) * range;
        float y2 = (float)sy + sinf(baseAngle - width) * range;
        float x3 = (float)sx + cosf(baseAngle + width) * range;
        float y3 = (float)sy + sinf(baseAngle + width) * range;
        DrawTriangleAA((float)sx, (float)sy, x2, y2, x3, y3, GetColor(0, 0, 0), TRUE);
        GraphBlendBlt(m_screen, m_screen, m_holeGraph, 255, DX_GRAPH_BLEND_RGBA_SELECT_MIX, DX_RGBA_SELECT_SRC_G, DX_RGBA_SELECT_SRC_G, DX_RGBA_SELECT_SRC_G, DX_RGBA_SELECT_SRC_R);
        SetDrawScreen(DX_SCREEN_BACK);
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 190); DrawGraph(0, 0, m_holeGraph, TRUE);
        SetDrawBlendMode(DX_BLENDMODE_ADD, 50); DrawTriangleAA((float)sx, (float)sy, x2, y2, x3, y3, GetColor(80, 80, 40), TRUE);
    }
    else {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 220); DrawBox(0, 0, 1280, 720, GetColor(0, 0, 15), TRUE);
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    // 5. UI
    int seconds = (int)(m_limitTimer / 60);
    DrawFormatString(50, 30, GetColor(0, 255, 255), "SCORE: %06d", m_currentScore);
    DrawFormatString(1040, 30, GetColor(255, 255, 255), "TIME: %02d:%02d", seconds / 60, seconds % 60);

    if (m_startTimer < 90) {
        m_startTimer++; SetFontSize(80); DrawString(450, 300, "探索開始", GetColor(255, 255, 0)); SetFontSize(20);
    }
    return SceneName::Ocean;
}