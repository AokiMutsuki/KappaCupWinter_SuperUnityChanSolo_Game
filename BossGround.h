#pragma once
class Player;
class UI;
class GameCamera;
class Mutant;
class GameOver;
class Slime;
class TurtleShell;
class LifeHeart;
class BossGround : public IGameObject
{
public:
	BossGround();
	~BossGround();
	bool Start();
	void Update();
	void Render(RenderContext& renderContext);

private:
	Vector3 m_position;
	ModelRender m_modelRender;
	UI* m_ui;
	Player* m_player;
	GameCamera* m_gameCamera;
	PhysicsStaticObject physicsStaticObject;
	Mutant* m_mutant;
	Slime* m_slime;
	TurtleShell* m_turtleshell;
	int Scoreboard = 0;
	float m_timer = 0.0f;
	int m_timeLimit = 120; // 秒数（120秒）
	std::vector<Slime*> m_slimes;
	std::vector<TurtleShell*> m_turtleshells;
	std::vector<LifeHeart*> m_lifeHearts;
	int m_life = 3;
	SoundSource* m_bgm;

};

