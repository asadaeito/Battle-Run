#pragma once
#include "sound/SoundSource.h"
class Ball;
class Enemy;
class GameCamera;
class MovingFloor;

class Player:public IGameObject
{
public:

	Player();
	~Player();
	
	//初期化処理やオブジェクトのポインターを取得
	bool Start();
	
	//更新処理
	void Update()override;
	
	//移動処理
	void Move();
	
	//回転
	void Rotation();
	
	//リスポーン
	void Respawn();
	
	//弾生成
	void NewBall();
	
	//ステート管理
	void ManageState();
	
	//プレイヤーのアニメーション再生
	void PlayerAnimation();
	
	//ダメージ処理
	void Damage();
	
	//プレイヤーのモデル描画
	void Render(RenderContext& rc);

	
	enum EnAnimationClip
	{
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Run,
		enAnimationClip_Jump,
		enAnimationClip_Num,
	};

	Vector3 m_position;//座標

	//プレイヤーの現在位置(ワールド座標)を取得する
	Vector3 GetPosition()const
	{
		return m_position;
	}

	//プレイヤーの現在の回転(向き)を取得する
	Quaternion GetRotation()const
	{
		 return m_rotation;
	}

	//プレイヤーの移動速度に加算する
	//例:移動床やダッシュなど追加速度を与えたい時に使用
	void AddMoveSpeed(const Vector3& addMoveSpeed)
	{
		m_moveSpeed += addMoveSpeed;
	}

	//プレイヤーに紐づいてるキャラクターコントローラーを取得する
	//衝突判定や移動防御を行うときに使用
	CharacterController& GetCharacterController()
	{
		return m_characterController;
	}

	//弾を発射中かどうかのフラグ
	bool isFire = false;

	//プレイヤーのHP
	int PlayerHP = 100;

	//敵と当たったと判定する半径
	float collisionRadius = 80.0;

	//無敵時間の残り秒数をカウント
	float invincibleTimer = 0.0f;

	//ダメージ後に無敵になる秒数
	float invincibleTime = 3.0f;
	
	//プレイヤーの死亡フラグ
	bool m_isDead = false;

private:
	//メンバー変数

	//プレイヤーのモデルレンダー
	ModelRender m_modelRender;
	
	//移動速度
	Vector3 m_moveSpeed;
	
	//回転
	Quaternion m_rotation;
	
	//アニメーション
	AnimationClip animationClips[enAnimationClip_Num];
	
	//移動、当たり判定
	CharacterController m_characterController;

	//同時に発射できる弾の最大数
	const int MaxBallCount = 1;

	//現在の状態を管理するステート
	int playerState;

	//現在ダッシュ中かどうか
	bool isDashing = false;
	
	//ポインター
	Enemy* m_enemy = nullptr;

	//ポインター
	GameCamera* m_gamecamera;

	MovingFloor* m_movingFloor;
	
	Ball* ball = nullptr;
	
	//現在管理している弾リスト
	std::vector<Ball*>balls;

};

