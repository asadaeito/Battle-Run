#pragma once
class Enemy;
class Player;
class Ball:public IGameObject
{
public:
	Ball();
	~Ball();

	//削除していいかどうかを返すメソッド()
	bool ShouldBeDeleted() const
	{
		//例えば「寿命が尽きたか」や「画面外に出たか」など判定を書く
		return m_isDead;
	}

	//移動速度をセット
	void SetVelocity(const Vector3& velocity);
	
	//位置をセット
	void SetPosition(const Vector3& pos);

	//現在位置を返す
	Vector3 GetPosition()const;

	//ダメージを返す関数
	int GetDamage()const { return ballDamage; }

private:
	
	//最大移動距離を超えているかチェックする
	void CheckMaxDistance();
	//移動処理
	void Move();
	//更新処理
	void Update();
	//描画処理
	void Render(RenderContext& rc);

	void Damage();

	//メンバー変数
	
	//移動速度
	Vector3 velocity;
	//座標
	Vector3 b_position;
	//発射開始地点
	Vector3 b_startPosition;
	//モデルレンダー
	ModelRender modelRender;

	Enemy* m_enemy = nullptr;

	Player* m_player = nullptr;

	//最大飛距離
	float b_maxDistance = 1500.0;

	//当たり判定の半径(調整可能)
	float collisionRadius = 100.0f;

	//ボールから受けるダメージ量
	int ballDamage = 10;
};

