#include "stdafx.h"
#include "GameOvere.h"
#include "Title.h"
#include"sound/SoundEngine.h"

GameOvere::GameOvere()
{
	GameOver_SpriteRender.Init("Assets/splite/GameOvere.DDS", 1920.0f, 1080.0f);
	g_soundEngine->ResistWaveFileBank(6, "Assets/sound/GameOver.wav");
	GameOverBGM = NewGO<SoundSource>(0);
	GameOverBGM->Init(6);
	GameOverBGM->Play(false);
}

GameOvere::~GameOvere()
{

}

void GameOvere::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Title>(0, "title");
		
		DeleteGO(GameOverBGM);
		DeleteGO(this);
	}
}

void GameOvere::Render(RenderContext& rc)
{
	GameOver_SpriteRender.Draw(rc);
}