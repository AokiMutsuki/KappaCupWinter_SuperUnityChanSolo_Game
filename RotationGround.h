#pragma once
class RotationGround : public IGameObject
{
public:
	RotationGround();
	~RotationGround();
	void Update();
	void SetPosition(const Vector3& pos);
	void SetRotation();
	void Render(RenderContext& renderContext);

private:
	ModelRender m_modelRender;

	Vector3 m_rotate;          // °‚Ì‰ñ“]‘¬“x
	float m_rot;               // ‰ñ“]”ÍˆÍ
	float m_elapsed;             // Œo‰ßŠÔ
	PhysicsStaticObject physicsStaticObject; // Õ“Ë”»’è—p



	Quaternion rotation;
};

