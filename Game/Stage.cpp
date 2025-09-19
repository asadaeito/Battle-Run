#include "stdafx.h"
#include "Stage.h"

Stage::Stage()
{
	m_modelRender.Init("Assets/modelData/stage/stage2.tkm");
	physicsStaticObject.CreateFromModel(m_modelRender.GetModel(),
	m_modelRender.GetModel().GetWorldMatrix());

	//“–‚½‚è”»’è‚Ì‰ÂŽ‹‰»
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
}

Stage::~Stage()
{

}

void Stage::Update()
{
	m_modelRender.Update();
}

void Stage::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}
