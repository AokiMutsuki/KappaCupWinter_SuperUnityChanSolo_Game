#pragma once
class Player;

class GoalPoint : public IGameObject
{
public:
	GoalPoint();
	~GoalPoint();
	void Update();
	void Render(RenderContext& renderContext);
	void SetPosition(const Vector3& pos);
	const Vector3& GetPosition() const {
		return m_position;
	}





private:
	ModelRender m_modelRender;
	Vector3 m_position;
	int Goal= 1;
	Player* m_player;
	Vector3 m_moveSpeed;
	float m_jumpTimer = 0.0f;
	float m_directionChangeTimer = 0.0f;

};

