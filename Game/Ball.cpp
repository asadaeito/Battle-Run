#include "stdafx.h"
#include "Ball.h"
#include "Enemy.h"
#include "Player.h"
#include "Result.h"
#include"sound/SoundEngine.h"
#include"sound/SoundSource.h"

Ball::Ball()
{
	//モデルを読み込む
	modelRender.Init("Assets/modelData/ball/bool.tkm");

	m_enemy = FindGO<Enemy>("enemy");

	m_player = FindGO<Player>("player");
}

Ball::~Ball()
{

}

void Ball::SetVelocity(const Vector3& velocity)
{
	//このBallオブジェクトが持っているメンバー変数velocityに
	//関数の引用として渡されたvelocityの値を代入する
	//(this->を付けることで「自分自身のメンバー変数」を明示している)
	this->velocity = velocity;
}

void Ball::SetPosition(const Vector3& pos)
{
	//ボールの位置を記録
	b_position = pos;
	//ボールの発射位置を記録
	b_startPosition = pos;
}

Vector3 Ball::GetPosition()const
{
	return b_position;
}

void Ball::Update()
{
	//モデルの描画用データに現在位置を反映
	modelRender.SetPosition(b_position);

	//最大移動距離
	CheckMaxDistance();

	//移動処理関数
	Move();

	Damage();

	//モデルを随時更新
	modelRender.Update();
}

void Ball::Damage()
{
	if (m_enemy != nullptr && m_player->isFire)
	{
		Vector3 diff = GetPosition() - m_enemy->enemyPosition;

		if (diff.Length() <= collisionRadius)
		{
			int damage = GetDamage();

			m_enemy->enemyHP -= damage;
			m_player->isFire = false;

			g_soundEngine->ResistWaveFileBank(2, "Assets/sound/collision.wav");
			SoundSource* se = NewGO<SoundSource>(0);
			se->Init(2);
			se->SetVolume(6.5);
			se->Play(false);

			DeleteGO(this);

			if (m_enemy->enemyHP <= 0)
			{
				m_enemy->enemy_isDead = true;
			}
		}
	}
}

void Ball::Move()
{
	//移動速度*経過時間(デルタタイム)を加算して、ボールの位置を更新
	b_position += velocity * g_gameTime->GetFrameDeltaTime();

	//簡易重力
	velocity.y -= 10.0f;
}

void Ball::CheckMaxDistance()
{
	//開始位置からの移動距離を計算
	Vector3 diff = b_position - b_startPosition;
	float distance = diff.Length();
	
	//一定距離を超えたら削除
	if (distance >= b_maxDistance)
	{
		DeleteGO(this);
	}
}

void Ball::Render(RenderContext& rc)
{
	modelRender.Draw(rc);
}