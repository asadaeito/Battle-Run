#pragma once
class Stage:public IGameObject
{
public:
	Stage();
	~Stage();
	void Update()override;
	void Render(RenderContext& rc);
private:

	ModelRender m_modelRender;
	PhysicsStaticObject physicsStaticObject;
};

