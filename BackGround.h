#pragma once
class BackGround : public IGameObject
{
public:
	BackGround();
	~BackGround();
	void Update();
	void Render(RenderContext& rc);


	ModelRender m_modelRender;
	Vector3 m_position;
	PhysicsStaticObject physicsStaticObject;
};

