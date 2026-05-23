#pragma once

class FadeTransition
{
public:
	FadeTransition();
	void Update(float deltaTime);
	void Draw();
	void fadeInStart();
	void fadeOutStart();

	bool isFade()const;
	bool isFadeOut()const;



private:






	bool isFadein;
	bool isFadeout;
	float alpha;
	float fadeSpeed;

};

