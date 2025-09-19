#pragma once
#include"sound/SoundSource.h";

class GameOvere:public IGameObject
{
public:
	GameOvere();
	~GameOvere();

	void Update();
	void Render(RenderContext& rc);

private:

	SpriteRender GameOver_SpriteRender;
	SoundSource* GameOverBGM;
};

