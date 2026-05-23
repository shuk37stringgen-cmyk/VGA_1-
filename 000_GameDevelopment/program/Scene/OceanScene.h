#pragma once
#include "Scene.h"
#include "..//Object/Player.h"
#include "../Object/Enemy.h"
#include "../Object/Debris.h"
#include "../Sound/SoundManager.h"
#include <dxe.h>
#include <vector>
#include <memory>

class OceanScene : public Scene {
private:
    std::shared_ptr<CollectionManager> colMgr;
    std::vector<std::shared_ptr<Enemy>> enemies;
    std::vector<std::shared_ptr<Debris>> debris;
    Player player;
    int depthLayer;

    int m_backImage;
    int m_frontimage;
    float m_camX, m_camY;

    bool m_isalibe;
    bool init = false;
    int img1 = 0;

    int m_screen;
    int m_holeGraph;
    bool m_initscreen = false;

    float m_limitTimer = 7200.0f;
    int m_currentScore = 0;
    float m_startTimer = 0;

    int Lightimage = -1;
    float m_recoveryTimer = 0.0f;
    bool m_isCallingMothership = false;

    // --- 追加: 終了フラグ ---
    bool m_isSceneEnd = false;

    int x = 200;
    int y = 300;
    int move = 5;

    //---煌めきエフェクト用変数---

    int m_shiningEffectImage = -1;
    int bableimage = -1;
    int bableframewidth = 1280;
    int bableframeheight = 720;
    int anime_frame = 10;
    int now_animation_frame = 0;
    int anime_time = 0;
    int anime_frame_time = 30;



public:
    OceanScene(std::shared_ptr<CollectionManager> cm);
    SceneName Initilize() override;
    void SpawnEnemies();
    void DebrisSpawn();
    SceneName Update() override;
};