#pragma once

#include "Level3DRender/LevelRender.h"
#include "Enemy.h"


class Player;
class BackGround;
class GameCamera;
class UI;
class Slime;
class TurtleShell;
class Mutant;
class GameOver;
class GameClear;
class GoalPoint;
class Enemy;
class LifeHeart;
class BossGround;
class Loding;
class MoveGround;
class RotationGround;
class Fireball;

class Game : public IGameObject
{
public:
	Game();
	~Game();


public:
	void Update();
	void Render(RenderContext& rc);
	

public:
	void AddScore(int value); 
	
	const Vector3& GetPosition() const {
		return m_position;
	}

	void StepSimulation(float deltaTime) {
		m_dynamicsWorld->stepSimulation(deltaTime);
	}

	void AddRigidBody(btRigidBody* body) {
		m_dynamicsWorld->addRigidBody(body);
	}

private:
	btDiscreteDynamicsWorld* m_dynamicsWorld = nullptr;
	Player* m_player; // プレイヤーのインスタンス
	FontRender m_fontRender;
	RotationGround* m_rotationGround;
	BackGround* m_backGround;
	GameCamera* m_gameCamera;
	SoundSource* m_bgm;
	Slime* m_slime;
	SkyCube* m_skycube;
	TurtleShell* m_turtleshell;
	UI* m_ui;
	Mutant* m_mutant;
	GameOver* m_gameOver;
	GameClear* m_gameClear;
	GoalPoint* m_goalPoint;
	LifeHeart* m_lifeHeart;
	BossGround* m_bossGround;
	Loding* m_loding;
	std::vector<Slime*> m_slimes;
	std::vector<TurtleShell*> m_turtleshells;
	std::vector<LifeHeart*> m_lifeHearts;
	std::vector<RotationGround*> m_rotationgrounds;
	MoveGround* m_moveGround;
	
	
private:
	int Scoreboard = 0;
	float m_timer = 0.0f;
	int m_timeLimit = 120;//制限時間（秒）
	int m_life = 3;
	int m_lostlife = 1;
	Vector3 m_position;
	int Goal = 1;
	int GoalCount = 0;
	bool m_isGameEnded = false;
	float m_damageCooldown = 0.0f;   // ← 追加


	bool m_isTransitioning = true;

	bool m_pendingExit = false;     // 次フレームで Game を破棄
	bool m_pendingGameOver = false; // 次フレームで GameOver 遷移
	bool m_pendingBossScene = false;
	SoundSource* bgm;
};



