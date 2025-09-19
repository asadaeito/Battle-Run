#include "stdafx.h"
#include "Item.h"
#include "Player.h"

Item::Item()
{
	
}

Item::~Item()
{

}

bool Item::Start()
{
	Item_ModelRender.Init("Assets/modelData/Item/Heal.tkm");

	Item_Position = { -500.0f,130.0f,2200.0f };

	m_player = FindGO<Player>("player");

	return true;
}

void Item::Move()
{
	Item_ModelRender.SetPosition(Item_Position);
}

void Item::Rotation()
{
	Item_Rotation.AddRotationDegY(2.0f);

	Item_ModelRender.SetPosition(Item_Position);
}

void Item::Update()
{
	Move();

	Rotation();

	Vector3 diff = m_player->m_position - Item_Position;

	if (diff.Length() <= 120.0f)
	{
		m_player->PlayerHP += Heal;

		DeleteGO(this);
	}

	Item_ModelRender.Update();
}

void Item::Render(RenderContext& rc)
{
	Item_ModelRender.Draw(rc);
}