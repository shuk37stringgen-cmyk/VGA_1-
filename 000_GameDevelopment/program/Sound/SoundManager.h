#pragma once
#include <dxe.h>
#include "DxLib.h"

class SoundManager {
public:
    static SoundManager* GetInstance() {
        static SoundManager instance;
        return &instance;
    }

    void LoadResources();
    void PlayBGM(int handle, bool loop = true);
    void PlaySE(int handle);
    void Release();
    void StopAllBGM();
	void StopBGM(int handle);


    // ÉQÉbÉ^Å[
	int GetBGM_Title() const { return m_bgmtitle; }
	int GetBGM_Game() const { return m_gamebgm; }
    int GetSE_Boost() const { return m_seBoost; }
    int GetSE_Select() const { return m_seSelect; }
	int GetSE_ArmSwitch() const { return m_seArmSwitch; }

private:
    SoundManager() : m_bgmtitle(-1),m_gamebgm(-1), m_seBoost(-1), m_seSelect(-1) ,m_seArmSwitch(-1){}

	//----BGM----//
    int m_bgmtitle;
    int m_gamebgm;


    int m_seBoost;
    int m_seSelect;
	int m_seArmSwitch;
};