#pragma once

class Player;
class Ball;

class Enemy:public IGameObject
{
public:
	Enemy();
	~Enemy();
	bool Start();
	void Update();
	void Rotation();
	void ManageState();
	void Animation();
	void Render(RenderContext& rc);

	//プレイヤーポインター
	Player* player;

	//ボールのポインター
	Ball* ball;

	//敵の現在位置
	Vector3 enemyPosition;

	//敵のHP
	int enemyHP = 150;

	//敵の攻撃力
	int AttackDamage = 20;

	//エネミーの生死フラグ
	bool enemy_isDead = false;

private:

	//追跡処理
	void Tracking(float deltaTime);
	
	// 突進・クールダウン処理
	void Attack(float deltaTime);


//メンバー変数

	enum EnemyAnimationClip
	{
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Run,
		enAnimationClip_Num,
	};

	//アニメーション
	AnimationClip animationClips[enAnimationClip_Num];

	//モデル描画
	ModelRender enemyModelRender;
	
	//敵の移動速度
	Vector3 enemyMoveSpeed;

	//回転
	Quaternion enemyRotaiton;

	//当たり判定
	CharacterController characterController;

	//ステート
	int enemyState = 0;

	//敵の突進速度
	float enemyDashSpeed = 330.0f;

	//攻撃のインターバル管理(何秒経ったか)
	float timeSinceLastAttack = 0.0f;
	
	//突進時間を計測するタイマー
	float dashTime = 0.0f;
	
	//クールダウン時間を計測するタイマー
	float cooldownTimer=0.0f;

	//追跡中かどうか示すフラグ
	bool isChasing = false;
	
	//突進中フラグ
	bool isDashing = false;
	
	//クールダウン中フラグ
	bool isCoolingDown = false;

};

