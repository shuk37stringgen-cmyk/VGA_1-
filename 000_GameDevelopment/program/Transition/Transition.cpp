#include <time.h>
#include <string>
#include <dxe.h>
#include <iostream>
#include "Transition.h"

FadeTransition::FadeTransition()
	:isFadein(false)
	, isFadeout(false)
	, alpha(0.0f)
	, fadeSpeed(2.0f) // 0.5f から修正。これで約0.5秒でフェードが終わります
{
}

void FadeTransition::Update(float deltaTime)
{
	if (isFadein) {
		alpha -= fadeSpeed * deltaTime;
		if (alpha <= 0.0f) {
			alpha = 0.0f;
			isFadein = false;
		}
	}
	if (isFadeout) {
		alpha += fadeSpeed * deltaTime;
		if (alpha >= 1.0f) {
			alpha = 1.0f;
		}
	}
}

void FadeTransition::Draw()
{
	if (isFadein || isFadeout) {
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(alpha * 255.0f));
		DrawBox(0, 0, 1280, 720, GetColor(0, 0, 0), true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}

void FadeTransition::fadeInStart()
{
	isFadein = true;
	isFadeout = false;
	alpha = 1.0f;
}

void FadeTransition::fadeOutStart()
{
	isFadeout = true;
	isFadein = false;
	alpha = 0.0f;
}

bool FadeTransition::isFade() const
{
	return isFadein || isFadeout;
}

bool FadeTransition::isFadeOut() const
{
	return alpha >= 1.0f;
}