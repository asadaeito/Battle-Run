#include "stdafx.h"
#include "Player.h"
#include "Ball.h"
#include "Enemy.h"
#include "GameOvere.h"
#include "GameCamera.h"
#include "MovingFloor.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

Player::Player()
{
	//アニメーションデータの読み込みと設定
	animationClips[enAnimationClip_Idle].Load("Assets/animData/idle.tka");
	animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	animationClips[enAnimationClip_Walk].Load("Assets/animData/walk.tka");
	animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	animationClips[enAnimationClip_Run].Load("Assets/animData/run.tka");
	animationClips[enAnimationClip_Run].SetLoopFlag(true);
	animationClips[enAnimationClip_Jump].Load("Assets/animData/jump.tka");
	animationClips[enAnimationClip_Jump].SetLoopFlag(false);

	//モデルとアニメーションの初期化
	m_modelRender.Init("Assets/modelData/unityChan.tkm",animationClips, enAnimationClip_Num, enModelUpAxisY);

	//キャラクターコントローラーを初期化(カプセル半径・高さ・初期位置)
	m_characterController.Init(25.0f, 75.0f, m_position);


}

Player::~Player()
{
	
}

bool Player::Start()
{
	//ゲーム開始時に呼ばれる。
	//↓の関連オブジェクトを取得する
	m_enemy = FindGO<Enemy>("enemy");
	
	m_gamecamera = FindGO<GameCamera>("gamecamera");

	m_movingFloor = FindGO<MovingFloor>("movingFloor");

	return true;
}

void Player::Update()
{
	Move();

	Rotation();

	ManageState();

	PlayerAnimation();

	Respawn();

	NewBall();

	m_modelRender.Update();

	Damage();

	//無敵時間のカウントダウン
	if (invincibleTimer > 0.0f)
	{
		invincibleTimer -= g_gameTime->GetFrameDeltaTime();
	}
}

void Player::Move()
{
		//x.zの移動速度を初期化
		m_moveSpeed.x = 0.0f;
		m_moveSpeed.z = 0.0f;
	
		//左スティックの入力量を取得する
		Vector3 stickL;
		stickL.x = g_pad[0]->GetLStickXF();
		stickL.y = g_pad[0]->GetLStickYF();
	
		//カメラの前方向と右方向のベクトルを持ってくる
		Vector3 forward = g_camera3D->GetForward();
		Vector3 right = g_camera3D->GetRight();
	
		//y方向に移動させない
		forward.y = 0.0f;
		right.y = 0.0f;
	
		//ダッシュ処理追加
		//Bボタン押しっぱなしっでダッシュ
		isDashing = g_pad[0]->IsPress(enButtonB);
		
		//三項演算子でダッシュか歩きかでスピードを変える
		float speed = isDashing ? 500.0f : 220.0f;
	
	
		//左スティックの入力量と120.0fを乗算
		forward*=stickL.y* speed;
		right*=stickL.x * speed;
	
		//移動速度に上記で計算したベクトルを加算する。
		m_moveSpeed += right + forward;
	
		//地面に着いていたら
		if (m_characterController.IsOnGround())
		{
			//重力をなくす
			m_moveSpeed.y = 0.0f;
			
			//Aボタンが押されたら
			if (g_pad[0]->IsTrigger(enButtonA))
			{
				//ジャンプさせる
				m_moveSpeed.y = 500.0f;
			}
		}
		//地面に着いていなかったら
		else
		{
			//重力を発生させる
			m_moveSpeed.y -= 10.0f;
		}
		//キャラクターコントローラーを使って座標を移動させる
		//m_position = m_characterController.Execute(m_moveSpeed, 1.0f / 60.0f);
	
		m_position = m_characterController.Execute(m_moveSpeed, g_gameTime->GetFrameDeltaTime());
		if (m_characterController.IsOnGround())
		{
			m_moveSpeed.y = 0.0f;
		}
	
		//絵描きさんに座標を教える
		m_modelRender.SetPosition(m_position);
}
	
void Player::ManageState()
{
	if (m_characterController.IsOnGround() == false)
	{
			//ジャンプ中はステート1
			playerState = 1;
			//ここでManageStateの処理を終了させる
			return;
	}
	if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	{
		if (isDashing)
		{
			//ダッシュはステート3
			playerState = 3;
		}
		else
		{
			//歩きはステート2
			playerState = 2;
		}
	}
	//xとzの移動速度がなかったら(スティックの入力がなかったら)
	else
	{
		//待機はステート0
		playerState = 0;
	}
}

void Player::PlayerAnimation()
{
		switch (playerState)
		{
			//プレイヤーステートが0（待機）だったら。
		case 0:
			m_modelRender.PlayAnimation(enAnimationClip_Idle);
			break;

			//プレイヤーステートが1（ジャンプ中）だったら。
		case 1:
			m_modelRender.PlayAnimation(enAnimationClip_Jump);
			break;

			//プレイヤーステートが2（歩き）だったら。
		case 2:
			m_modelRender.PlayAnimation(enAnimationClip_Walk);
			break;

			//プレイヤーステートが3(ダッシュ)だったら。
		case 3:
			m_modelRender.PlayAnimation(enAnimationClip_Run);
			break;
		}
}

void Player::Rotation()
{
		//xかzの移動速度があったら(スティックの入力があったら)。
		if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
		{
			//キャラクターの方向を変える。
			m_rotation.SetRotationYFromDirectionXZ(m_moveSpeed);
			//回転を絵描きさんに教える
			m_modelRender.SetRotation(m_rotation);
		}
}


void Player::NewBall()
{

	//ballsに入っている全ボールをスキャンして、削除対象のものだけ取り除く
	for (auto it = balls.begin(); it != balls.end();)
	{
		//現在のイテレータが指すボールを取り出す
		Ball* ball = *it;

		//このボールが削除対象かどうか判定
		if (ball->ShouldBeDeleted())
		{
			//erase()は削除した要素の次を指すイテレータを返すので
			//その戻り値をitに代入してループを継続する
			it = balls.erase(it);
		}
		else
		{
			//削除しなかった場合は手動で次の要素へ進める
			++it;
		}
	}

	if (g_pad[0]->IsTrigger(enButtonY))
	{
		//弾の最大発射数を確認
		//上限に達していたらreturnして、これ以上発射できないようにする。
		if (balls.size() >= MaxBallCount)
		{
			return;
		}
		
		isFire = true;

		//弾を生成
		ball = NewGO<Ball>(0, "ball");

		//プレイヤーの位置+ちょっと上から発射
		Vector3 b_startPosition = GetPosition() + Vector3(0, 100, 0);

		//発射方向ベクトル(デフォルトはz方向=前方)
		Vector3 direction = Vector3(0, 0, 1);
		
		//プレイヤーの現在の回転(向き)を取得してdirectionに適用
		//→プレイヤーが向いてる方向に発射方向を変える
		Quaternion rot = GetRotation();
		rot.Apply(direction);

		//ボールに初期位置と速度を設定
		ball->SetPosition(b_startPosition);//開始位置
		ball->SetVelocity(direction * 1800.0f);//速度設定
		
		//管理用のコンテナに新しいボールを追加
		//新しく生成したball(ボールのポインター)をballsというリストに追加して管理する
		balls.push_back(ball);

		g_soundEngine->ResistWaveFileBank(1, "Assets/sound/ball.wav");
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(1);
		se->Play(false);
		se->SetVolume(7.5);
		
	}
}

void Player::Respawn()
{
	if (m_position.y < -400.0f)
	{
		m_position = Vector3(0.0f, 0.0f, 0.0f);
		m_modelRender.SetPosition(m_position);
		//当たり判定の位置もリセットする
		m_characterController.SetPosition(m_position);
		//モデルの位置もリセット(見た目用)
		m_position = m_position;
	}
}

void Player::Damage()
{
	//敵オブジェクトが存在するか確認
	//nullptrの場合は何もせず終了
	if (m_enemy != nullptr)
	{
		//プレイヤーの現在位置と敵の位置の差分ベクトルを計算
		//長さ(diff.Length())がプレイヤーと敵の距離になる
		Vector3 diff = GetPosition() - m_enemy->enemyPosition;

		//無敵時間中はダメージを受けない
		//invivcibleTimerが0より大きい=無敵状態が残っているので処理を中断してreturn
		if (invincibleTimer > 0.0f)return;

		//当たり判定:
		//diff.Lenght()で距離を測り、collisionRadius以下なら敵に当たったと判定
		if (diff.Length() <= collisionRadius)
		{
			//ダメージ計算:
			//敵が持っている攻撃力(AttackDamage)だけPlayerのHPを減らす
			PlayerHP -= m_enemy->AttackDamage;

			//ダメージを受けた直後は一定時間無敵状態にする
			//invincibleTimer(秒)がカウントされ、Update内で減少していく
			invincibleTimer = invincibleTime;

			//PlayerHPが0になったら死亡フラグを立てる
			if (PlayerHP <= 0)
			{
				//死亡フラグを立てる
				m_isDead = true;
			}
		}
	}
}

//描画処理
void Player::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}