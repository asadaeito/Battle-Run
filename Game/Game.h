#pragma once
#include"sound/SoundSource.h"
#include "Level3DRender/LevelRender.h"

class Player;
class Stage;
class GameCamera;
class MovingFloor;
class Enemy;
class GameOvere;
class Ball;
class Item;

class Game : public IGameObject
{
public:

	//メンバー関数
	Game();
	~Game();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

private:
	
	//空(スカイキューブ)の初期化
	void InitSky();

	//メンバー変数
	FontRender fontRenderPlayerHP;
	ModelRender m_modelRender;
	Vector3 m_pos;

	//各ゲームオブジェクトの参照
	Stage* stage;
	Player* m_player;
	GameCamera* m_gameCamera;
	MovingFloor* m_movingFloor;
	Enemy* enemy;
	GameOvere* gameOvere;
	Ball* ball;
	Item* item;

	SoundSource* gameBGM;

	//空の描画用
	SkyCube*m_skyCube = nullptr;
	int m_skyCubeType = enSkyCubeType_Day;
};

