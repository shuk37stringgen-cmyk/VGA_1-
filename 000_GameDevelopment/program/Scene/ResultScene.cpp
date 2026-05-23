#include "ResultScene.h"
#include "DxLib.h"

ResultScene::ResultScene(std::shared_ptr<CollectionManager> cm)
    : colMgr(cm) {
}

SceneName ResultScene::Initilize() {
    auto sound = SoundManager::GetInstance();
    sound->StopBGM(sound->GetBGM_Game());

    m_resultImage = LoadGraph("resource/graphics/backimage/ScoreImage.jpg");

    // 初期化時にも描画状態をリセット
    ResetDrawSettings();

    return SceneName::Result;
}

SceneName ResultScene::Update() {
    // 毎フレーム、描画先と描画モードをクリーンな状態にする
    ResetDrawSettings();

    // 背景描画
    DrawGraph(0, 0, m_resultImage, TRUE);

    // スコア等のUI描画
    DrawUI();

    // エンターキーでセレクト画面へ
    if (CheckHitKey(KEY_INPUT_RETURN)) {
        return SceneName::Select;
    }

    return SceneName::Result;
}

void ResultScene::ResetDrawSettings() {
    // OceanSceneでのエフェクト（ブレンドや輝度）が残らないように確実にリセット
    SetDrawScreen(DX_SCREEN_BACK);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    SetDrawBright(255, 255, 255);
}

void ResultScene::DrawUI() {
    SetFontSize(RESULT_FONT_SIZE);

    // スコア表示 (中央付近に配置)
    DrawFormatString(300, 300, GetColor(255, 255, 0), "SCORE: %d", colMgr->lastScore);

  
     SetFontSize(30);
     DrawString(500, 600, "Press ENTER to Return", GetColor(255, 255, 255));
}