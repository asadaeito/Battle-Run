#include "stdafx.h"
#include "Result.h"
#include "Title.h"
#include "sound/SoundEngine.h"

Result::Result()
{
	Result_spriteRender.Init("Assets/splite/Result.DDS", 1920.0f, 1080.0f);
	
	g_soundEngine->ResistWaveFileBank(5, "Assets/sound/Result.wav");
	ResultBGM = NewGO<SoundSource>(0);
	ResultBGM->Init(5);
	ResultBGM->Play(false);
}

Result::~Result()
{
	
}

void Result::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Title>(0,"title");

		DeleteGO(ResultBGM);
		DeleteGO(this);
	}
}

void Result::Render(RenderContext& rc)
{
	Result_spriteRender.Draw(rc);
}
