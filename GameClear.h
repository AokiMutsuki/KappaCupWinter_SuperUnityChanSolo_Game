#pragma once

class Game;
class Player;
class Title;
class GoalPoint;
class BossGround;
class GameClear : public IGameObject
{
public:
	GameClear();
	~GameClear();
	void Update();
	void Render(RenderContext& renderContext);

private:
	SpriteRender m_spriteRender;
	Vector3 m_position;
	float m_timer = 0.0f;
	

};

