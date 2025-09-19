#pragma once
class Player;
class Item:public IGameObject
{
public:
	Item();
	~Item();

	bool Start();
	void Move();
	void Rotation();
	void Update();
	void Render(RenderContext& rc);

	Vector3 Item_Position;
	Player* m_player;

	int Heal = 50;
private:
	ModelRender Item_ModelRender;
	Quaternion Item_Rotation;
};

