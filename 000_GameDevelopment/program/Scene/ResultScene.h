#pragma once
#include "Scene.h"
#include <memory>
#include "../Sound/SoundManager.h"

class ResultScene : public Scene {
private:
    // --- システム・管理 ---
    std::shared_ptr<CollectionManager> colMgr;

    // --- 定数 ---
    const int SCREEN_WIDTH = 1280;
    const int SCREEN_HEIGHT = 720;
    const int RESULT_FONT_SIZE = 40;

    // --- グラフィック ---
    int m_resultImage = -1;

public:
    ResultScene(std::shared_ptr<CollectionManager> cm);
    ~ResultScene() = default;

    SceneName Initilize() override;
    SceneName Update() override;

private:
    void ResetDrawSettings();
    void DrawUI();
};