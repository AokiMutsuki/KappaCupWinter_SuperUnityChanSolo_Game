#pragma once
class MoveGround : public IGameObject
{
public:
	MoveGround();
	~MoveGround();
	bool Start();
	void Update();
	void SetPosition(const Vector3& pos);
	void Render(RenderContext& rc);

private:
	Vector3 m_position;
	ModelRender m_modelRender;
	Vector3 m_velocity;          // °‚ÌˆÚ“®‘¬“x
	float m_range;               // ˆÚ“®”ÍˆÍ
	float m_elapsed;             // Œo‰ßŠÔ
	PhysicsStaticObject physicsStaticObject; // Õ“Ë”»’è—p



};

