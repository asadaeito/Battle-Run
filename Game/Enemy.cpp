#include "stdafx.h"
#include "Enemy.h"
#include "Player.h"
#include "Ball.h"

Enemy::Enemy()
{
	//アニメーションデータを読み込む
	animationClips[enAnimationClip_Idle].Load("Assets/animData/idle.tka");
	animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	animationClips[enAnimationClip_Walk].Load("Assets/animData/walk.tka");
	animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	animationClips[enAnimationClip_Run].Load("Assets/animData/run.tka");
	animationClips[enAnimationClip_Run].SetLoopFlag(true);
}

Enemy::~Enemy()
{

}

bool Enemy::Start()
{
	//モデルを初期化
	enemyModelRender.Init("Assets/modelData/unityChan.tkm",animationClips,enAnimationClip_Num,enModelUpAxisY);

	//初期座標
	enemyPosition = { 0.0f, 130.0f, 2500.0f };
	
	//初期化、半径25,高さ75で当たり判定のカプセルを生成
	characterController.Init(25.0f, 75.0f, enemyPosition);

	//モデルの座標をセット
	enemyModelRender.SetPosition(enemyPosition);

	//モデルの大きさ
	enemyModelRender.SetScale({ 1.0f, 1.0f, 1.0f });
	
	//オブジェクトの参照を取得

	ball = FindGO<Ball>("ball");

	player=FindGO<Player>("player");

	return true;//trueを返すことでGameObjectの初期化完了を示す
}



void Enemy::Update()
{
	//1フレームに経過した時間(秒)を一度だけ取得
	float deltaTime = g_gameTime->GetFrameDeltaTime();

	//追跡処理にdeltaTimeを渡す
	Tracking(deltaTime);

	//攻撃処理にdeltaTimeを渡す
	Attack(deltaTime);

	//回転
	Rotation();
	
	//ステート管理
	ManageState();

	//アニメーション
	Animation();

	//モデルの更新(アニメーションなど)
	enemyModelRender.Update();

}

void Enemy::Tracking(float deltaTime)
{

	//速度
	enemyMoveSpeed = { 0.0f,0.0f,0.0f };

	//プレイヤーが死んでいるかどうかをチェックする
	//死んでいたら追跡フラグをfalseにして処理を抜ける
	if (player->IsDead())
	{
		isChasing = false;
		return;
	}
		
	//プレイヤーの現在位置を取得
	Vector3 Player_Pos = player->GetPosition();

	//敵の位置からプレイヤーへのベクトルを求める
	Vector3 diff = Player_Pos - enemyPosition;

	//距離を計算
	float distance = diff.Length();

	//追跡開始する距離
	const float chaseRange = 660.0f;

	//まだ追跡してない かつ プレイヤーが範囲内に入ったら追跡を開始
	if (!isChasing && distance < chaseRange)
	{
		isChasing = true;
	}

	//追跡中 かつ 攻撃(突進)やクールダウン中でない時のみ移動する
	if (isChasing&&!isDashing&&!isCoolingDown)
	{
		//方向ベクトルを正規化して長さ1にする
		//向きだけを取り出すことで、距離に関係なく一定速度で移動できるようになる
		diff.Normalize();

		float speedValue = 200.0f;//速さ

		enemyMoveSpeed = diff * speedValue;

		//キャラクターコントローラーを使って移動
		enemyPosition = characterController.Execute(enemyMoveSpeed,1.0f / 60.0f);
		
		//モデルの描画位置を更新する(見た目を新しい位置に反映)
		enemyModelRender.SetPosition(enemyPosition);
	}
}



void Enemy::Attack(float deltaTime)
{
	//【クールダウン中】の処理
	if (isCoolingDown)
	{
		cooldownTimer += deltaTime;
		if (cooldownTimer >= 2.0f)//2秒経ったらクールダウン終了
		{
			//クールダウン終了
			isCoolingDown = false;
			cooldownTimer = 0.0f;
		}
		return; //ここで処理を抜ける
	}

	//【突進中】の処理
	if (isDashing)
	{
		//プレイヤーの現在位置を取得
		Vector3 PlayerPosition = player->GetPosition();

		//現在の敵の位置を取得
		Vector3 enemyPositon = characterController.GetPosition();
		
		//プレイヤー方向へのベクトルを算出
		Vector3 diff = PlayerPosition - enemyPosition;
		
		//正規化して長さを1にする(向きだけ取り出す)
		diff.Normalize();

		//向いてる方向をプレイヤー方向に合わせる(Y軸回転のみ)
		enemyRotaiton.SetRotationYFromDirectionXZ(diff);
		enemyModelRender.SetRotation(enemyRotaiton);

		//突進速度ベクトルを計算(速さ×向き)
		Vector3 dashVector = diff * enemyDashSpeed;

		//キャラクターコントローラーを使って突進移動を実行し、新しい位置を渡す
		enemyPosition = characterController.Execute(dashVector, deltaTime);

		//モデルの見た目の座標を更新する
		enemyModelRender.SetPosition(enemyPosition);
		
		//突進開始からの経過時間を計測
		dashTime += deltaTime;

	
		if (dashTime >= 3.0f)//3秒で突進終わり
		{
			isDashing = false;
			dashTime = 0.0f;
			isCoolingDown = true;//突進後はクールダウンの処理を起動
		}
		return;
	}


	//【通常時】突進していない状態の時の処理
	//最後に突進した時からの経過時間を加算
	timeSinceLastAttack += deltaTime;

	//5秒経過かつ追跡中
	if (timeSinceLastAttack >= 5.0f && isChasing)
	{
		isDashing = true;//突進開始のフラグを立てる

		timeSinceLastAttack = 0.0f;//経過タイマーリセット
	}
}

void Enemy::ManageState()
{
	if (isDashing)
	{
		enemyState = 2;//Run
		return;
	}

	//x,z方向に速度があれば歩行(walk)
	if (fabsf(enemyMoveSpeed.x) >= 0.001f || fabsf(enemyMoveSpeed.z) >= 0.001f)
	{
		{
			enemyState = 1;//Walk
		}
	}
	//x.zの移動速度が無ければ待機(Idle)
	else 
	{
		enemyState = 0;
	}
}

void Enemy::Animation()
{
	switch (enemyState)
	{
		case 0://Idle
			enemyModelRender.PlayAnimation(enAnimationClip_Idle);
			break;
		case 1://Walk
			enemyModelRender.PlayAnimation(enAnimationClip_Walk);
			break;
		case 2://Run
			enemyModelRender.PlayAnimation(enAnimationClip_Run);
			break;
	}
}

void Enemy::Rotation()
{
	if (fabsf(enemyMoveSpeed.x) >= 0.001f || fabsf(enemyMoveSpeed.z) >= 0.001f)
	{
		enemyRotaiton.SetRotationYFromDirectionXZ(enemyMoveSpeed);

		enemyModelRender.SetRotation(enemyRotaiton);
	}
}

void Enemy::Render(RenderContext& rc)
{
	enemyModelRender.Draw(rc);
}
