#include "DxLib.h"
#include "Scene.h"
#include "SelectScene.h"
#include "OceanScene.h"
#include "ResultScene.h"
#include "..//Transition/Transition.h"
#include "..//Sound/SoundManager.h"
#include <memory>
#include <math.h>

// --- TitleSceneの実装 ---
class TitleScene : public Scene {
public:
    SceneName Initilize() override {
        m_titleImage = LoadGraph("resource/graphics/backimage/BackImage2.png");
        m_playerImage = LoadGraph("resource/graphics/backimage/Title_Image_2.PNG");
        m_bubbleImage = LoadGraph("resource/graphics/Effect/Bable.png");
        m_logoImage = LoadGraph("resource/graphics/backimage/TitleImageLogo.png");
        m_btnImage = LoadGraph("resource/graphics/backimage/StartButton.png");
        m_shiningEffectImage = LoadGraph("resource/graphics/Effect/spritesheet (11).png");
		m_lightImage = LoadGraph("resource/graphics/Effect/LightImage.png");

        m_isBeating = false;
        m_beatTimer = 0;
        m_startScale = 1.0f;

        return SceneName::Title;
    }

    SceneName Update() override {
        auto sound = SoundManager::GetInstance();
        sound->PlayBGM(sound->GetBGM_Title());

        // 泡のアニメーション
        m_animeTime++;
        if (m_animeTime % m_animeFrameTime == 0) {
            m_nowAnimFrame = (m_nowAnimFrame + 1) % m_totalAnimFrames;
        }
        int srcX = m_nowAnimFrame * m_bubbleWidth;

        // エフェクトのアニメーション
        anime_time++;
        if (anime_time >= anime_frame_time) {
            now_animation_frame++;
            anime_time = 0;
            if (now_animation_frame >= anime_frame) {
                now_animation_frame = 0;
            }
        }

        // 入力判定
        if (CheckHitKey(KEY_INPUT_SPACE) && !m_isBeating) {
            m_isBeating = true;
            m_beatTimer = 0;
            sound->PlaySE(sound->GetSE_Select());
        }

        if (m_isBeating) {
            m_beatTimer++;
            float angle = (3.14159f * m_beatTimer) / 20.0f;
            m_startScale = 1.0f + sinf(angle) * 0.3f;

            if (m_beatTimer >= 20) {
                m_isBeating = false;
                return SceneName::Select;
            }
        }

        // 描画
        DrawGraph(0, 0, m_titleImage, TRUE);
        DrawRectGraph(950, 30, srcX, 0, m_bubbleWidth, m_bubbleHeight, m_bubbleImage, TRUE, FALSE);
        DrawGraph(0, 0, m_playerImage, TRUE);
        DrawRectGraph(1060, 0, srcX, 0, m_bubbleWidth, m_bubbleHeight, m_bubbleImage, TRUE, FALSE);
        DrawRectGraph(1110, 200, srcX, 0, m_bubbleWidth, m_bubbleHeight, m_bubbleImage, TRUE, TRUE);
		

        int imgW, imgH;
        GetGraphSize(m_shiningEffectImage, &imgW, &imgH);
        int frameWidth = imgW / anime_frame;
        DrawRectGraph(0, 0, now_animation_frame * frameWidth, 0, frameWidth, imgH, m_shiningEffectImage, TRUE, FALSE);

        DrawGraph(0, 50, m_logoImage, TRUE);
        DrawRotaGraph(400, 450, (double)m_startScale, 0.0, m_btnImage, TRUE);
        DrawGraph(-100, 0, m_lightImage, TRUE);
        return SceneName::Title;
    }

private:
    int m_titleImage = -1, m_playerImage = -1, m_logoImage = -1, m_btnImage = -1;
    int m_bubbleImage = -1;
    int m_bubbleWidth = 150, m_bubbleHeight = 150;
    int m_totalAnimFrames = 10, m_nowAnimFrame = 0;
    int m_animeTime = 0, m_animeFrameTime = 10;
    int m_beatTimer = 0;
    bool m_isBeating = false;
    float m_startScale = 1.0f;
	int m_lightImage = -1;

    int m_shiningEffectImage = -1;
    int bableimage = -1;
    int bableframewidth = 1280;
    int bableframeheight = 720;
    int anime_frame = 10;
    int now_animation_frame = 0;
    int anime_time = 0;
    int anime_frame_time = 30;
};

// --- メインループ ---
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    ChangeWindowMode(TRUE);
    SetGraphMode(1280, 720, 32);
    if (DxLib_Init() == -1) return -1;
    SetDrawScreen(DX_SCREEN_BACK);

    SoundManager::GetInstance()->LoadResources();

    auto colMgr = std::make_shared<CollectionManager>();
    std::unique_ptr<Scene> currentScene = std::make_unique<TitleScene>();
    currentScene->Initilize();

    SceneName activeScene = SceneName::Title;
    SceneName nextSceneName = SceneName::Title;

    FadeTransition fade;
    fade.fadeInStart();

    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0) {
        ClearDrawScreen();

        fade.Update(0.016f);

        // シーン更新
        if (!fade.isFade()) {
            SceneName next = currentScene->Update();
            if (next != activeScene) {
                nextSceneName = next;
                fade.fadeOutStart();
            }
        }

        // シーン切り替え
        if (fade.isFadeOut()) {
            activeScene = nextSceneName;

            if (activeScene == SceneName::Title)       currentScene = std::make_unique<TitleScene>();
            else if (activeScene == SceneName::Select) currentScene = std::make_unique<SelectScene>();
            else if (activeScene == SceneName::Ocean)  currentScene = std::make_unique<OceanScene>(colMgr);
            else if (activeScene == SceneName::Result) currentScene = std::make_unique<ResultScene>(colMgr);

            if (currentScene) {
                currentScene->Initilize();
            }
            fade.fadeInStart();
        }

        fade.Draw();
        ScreenFlip();
    }

    DxLib_End();
    return 0;
}