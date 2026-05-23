#pragma once
#include "Scene.h"
#include <dxe.h>
#include <vector>
#include <memory>
#include "../Sound/SoundManager.h"


enum Select
{
	INGAME,
	DOG,
	LIBRARY
};


class SelectScene : public Scene {
private:
	
	bool m_islibraryopen = false;
	bool m_isstageopen = false;
	bool m_isgamestart = false;

	int m_librarybuttonimage  = -1;
	int m_stagebuttonimage = -1;
	int m_startbuttonimege = -1;

	int m_bgimage = -1;

	bool currentSelect = false;
	int dogimage = -1;
	int ingameimage = -1;
	int libraryimage = -1;
	
	int m_selectIndex = 0; // 0:íÜâõ, 1:ç∂, 2:âE
   

public:
  
    SceneName Initilize() override;
   
    SceneName Update() override;
    //SceneName Draw() override;
};