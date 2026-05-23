#include "SoundManager.h"

void SoundManager::LoadResources() {
    // --- BGM ---
    // タイトル用
    m_bgmtitle = LoadSoundMem("resource/sound/BGM/BlueBGm.wav");
    SetVolumeSoundMem(m_bgmtitle,7500);

    // ゲーム本編用
    m_gamebgm = LoadSoundMem("resource/sound/BGM/Game_BGM.wav");
    SetVolumeSoundMem(m_gamebgm,2000);

    // --- SE ---
    m_seBoost = LoadSoundMem("resource/sounds/WhaleSE/");
    m_seSelect = LoadSoundMem("resource/sounds/WhaleSE/");
    m_seArmSwitch = LoadSoundMem("resource/sounds/WhaleSE/armSE.wav");
    SetVolumeSoundMem(m_seArmSwitch, 7500);
}

void SoundManager::PlayBGM(int handle, bool loop) {
    if (handle == -1) return;
    if (CheckSoundMem(handle) == 0) {
        PlaySoundMem(handle, loop ? DX_PLAYTYPE_LOOP : DX_PLAYTYPE_BACK);
    }
}

void SoundManager::PlaySE(int handle) {
    if (handle == -1) return;
    PlaySoundMem(handle, DX_PLAYTYPE_BACK);
}

void SoundManager::Release() {
    DeleteSoundMem(m_bgmtitle);
    DeleteSoundMem(m_gamebgm);
    DeleteSoundMem(m_seBoost);
    DeleteSoundMem(m_seSelect);
	DeleteSoundMem(m_seArmSwitch);
}

void SoundManager::StopAllBGM() {
    StopSoundMem(m_bgmtitle);
    StopSoundMem(m_gamebgm);
}

// 指定した音を止める
void SoundManager::StopBGM(int handle) {
    if (handle != -1) {
        StopSoundMem(handle);
    }
}