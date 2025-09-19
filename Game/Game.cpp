#include"stdafx.h"
#include"Game.h"
#include"Stage.h"
#include"Player.h"
#include"GameCamera.h"
#include"MovingFloor.h"
#include"nature/SkyCube.h"
#include"Enemy.h"
#include"GameOvere.h"
#include"Ball.h"
#include"Result.h"
#include"Item.h"
#include"sound/SoundEngine.h"

Game::Game()
{
	//プレイヤーを生成
	m_player = NewGO<Player>(0, "player");

	//ゲーム用カメラを生成
	m_gameCamera = NewGO<GameCamera>(0, "gamecamera");

	//ステージを生成
	stage = NewGO<Stage>(0, "stage");

	//移動床を生成し、座標を設定する
	m_movingFloor = NewGO<MovingFloor>(0, "movingFloor");
	m_movingFloor->SetPosition(Vector3(0.0f, 30.0f, 1400.0f));
	
	//敵キャラクターを生成
	enemy = NewGO<Enemy>(0, "enemy");

	//アイテムを生成
	item = NewGO<Item>(1, "item1");

	//敵が追いかける対象(プレイヤー)を敵を渡す
	enemy->player = m_player;

	g_soundEngine->ResistWaveFileBank(3, "Assets/sound/GameBGM.wav");
	gameBGM = NewGO<SoundSource>(0);
	gameBGM->Init(3);
	gameBGM->Play(true);
}

Game::~Game()
{
		

		DeleteGO(m_player);

		DeleteGO(stage);

		DeleteGO(m_gameCamera);

		DeleteGO(m_movingFloor);

		DeleteGO(enemy);

		DeleteGO(item);

		DeleteGO(gameBGM);
}

void Game::InitSky()
{
	//既に存在するSkyCubeがあれば削除
	DeleteGO(m_skyCube);

	//新しいSkyCubeを生成
	m_skyCube = NewGO<SkyCube>(0, "skycube");

	//空の明るさ
	m_skyCube->SetLuminance(1.0f);

	//SkyCubeの種類の設定
	m_skyCube->SetType((EnSkyCubeType)m_skyCubeType);

	//環境光の計算のためのIBLテクスチャをセットする
	g_renderingEngine->SetAmbientByIBLTexture(m_skyCube->GetTextureFilePath(), 1.0f);
	
	//環境日光の影響が分かりやすいように、ディレクションはオフに
	g_renderingEngine->SetDirectionLight(0, g_vec3Zero, g_vec3Zero);
}

bool Game::Start()
{
	InitSky();

	return true;
}

void Game::Update()
{
	//プレイヤーが死亡しているか確認
	if (m_player && m_player->m_isDead)
	{
		if (gameBGM)
		{
			gameBGM->Stop();
			DeleteGO(gameBGM);
			gameBGM = nullptr;
		}
		//ゲームオーバー画面を生成
		NewGO<GameOvere>(0, "gameOvere");

		//Game自体を削除
		DeleteGO(gameBGM);
		DeleteGO(this);
		return;
	}

	//敵が倒されているか確認
	if (enemy && enemy->enemy_isDead)
	{
		if (gameBGM)
		{
			gameBGM->Stop();
			DeleteGO(gameBGM);
			gameBGM = nullptr;
		}
		
		//リザルト画面を生成
		NewGO<Result>(0, "result");
		
		//敵とこのGame自体を削除
		DeleteGO(enemy);
		DeleteGO(this);
		return;
	}

	//プレイヤーのHPを画面に表示する処理
	if (m_player)
	{
		wchar_t PlayerHP_Text[256];
		swprintf_s(PlayerHP_Text, 256, L"現在のHP:%d", m_player->PlayerHP);
		fontRenderPlayerHP.SetText(PlayerHP_Text);
		fontRenderPlayerHP.SetPosition({ 550.0f,430.0f,100.0f });
		fontRenderPlayerHP.SetScale(1.5f);
		fontRenderPlayerHP.SetColor(g_vec4Yellow);
	}
}

void Game::Render(RenderContext& rc)
{
	//プレイヤーHPのフォントを描画する
	fontRenderPlayerHP.Draw(rc);
}