#include "SelectScene.h"
#include <cmath>

SceneName SelectScene::Initilize() {
    m_bgimage = LoadGraph("resource/graphics/backimage/MatherImage.png");
    dogimage = LoadGraph("resource/graphics/backimage/RankingImage.png");
    libraryimage = LoadGraph("resource/graphics/backimage/ManualImage.png");

    auto sound = SoundManager::GetInstance();
    sound->StopBGM(sound->GetBGM_Game());

    m_selectIndex = 0; // 0:中央, 1:左, 2:右
    return SceneName::Select;
}

SceneName SelectScene::Update() {

    auto sound = SoundManager::GetInstance();
    sound->PlayBGM(sound->GetBGM_Title()); // 管理クラスから

    // --- パッド状態の取得 ---
    int padInput = GetJoypadInputState(DX_INPUT_PAD1);
    int stickX, stickY;
    GetJoypadAnalogInput(&stickX, &stickY, DX_INPUT_PAD1);
    const int DEADZONE = 600;

    // --- 1. 入力による状態遷移 ---

    // 左・右・上で状態を切り替える
    if (CheckHitKey(KEY_INPUT_LEFT) || (padInput & PAD_INPUT_LEFT) || stickX < -DEADZONE) {
        m_selectIndex = 1; // Ranking
    }
    else if (CheckHitKey(KEY_INPUT_RIGHT) || (padInput & PAD_INPUT_RIGHT) || stickX > DEADZONE) {
        m_selectIndex = 2; // Manual
    }
    else if (CheckHitKey(KEY_INPUT_UP) || (padInput & PAD_INPUT_UP) || stickY < -DEADZONE) {
        m_selectIndex = 0; // 中央に戻る
    }

    // --- 2. 決定処理 ---
   
    if (m_selectIndex == 0) {
        if (CheckHitKey(KEY_INPUT_O) || (padInput & PAD_INPUT_2)) {
            return SceneName::Ocean; // ここで即リターン！
        }
    }

    // --- 3. 描画処理 ---
    DrawGraph(0, 0, m_bgimage, TRUE);

    if (m_selectIndex == 1) {
        // Ranking表示
        DrawGraph(0, 0, dogimage, TRUE);
        DrawString(540, 550, "--- RANKING ---", GetColor(255, 255, 0));
        DrawString(500, 600, "↑キーでメニューに戻る", GetColor(180, 180, 180));
    }
    else if (m_selectIndex == 2) {
        // 操作説明表示
        DrawGraph(0, 0, libraryimage, TRUE);
        DrawString(540, 550, "--- MANUAL ---", GetColor(0, 255, 255));
        DrawString(500, 600, "↑キーでメニューに戻る", GetColor(180, 180, 180));
    }
    else {
        // 中央：ゲーム開始待機
        SetFontSize(40);
        DrawString(500, 300, "GAME START", GetColor(255, 255, 255));
        SetFontSize(20);
        DrawString(510, 380, "[O] or [〇] で潜水開始", GetColor(255, 255, 255));

        DrawString(200, 450, "← RANKING (LEFT)", GetColor(150, 150, 150));
        DrawString(850, 450, "MANUAL (RIGHT) →", GetColor(150, 150, 150));
    }

    
    return SceneName::Select;
}