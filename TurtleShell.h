#pragma once
#include "Enemy.h"

class Player;
class UI;
class Game;
class TurtleShell : public Enemy
{
public:
	TurtleShell();
	~TurtleShell();
	void Update();
	void Render(RenderContext& renderContext);
	bool SetRotation();
	bool CheckStomped(const Player& player);
	bool IsScoreAdded() const { return m_isScoreAdded; }
	void MarkScoreAdded() { m_isScoreAdded = true; }
	void SetPosition(const Vector3& pos);
	bool IsInDangerZone(const Vector3& pos) {
		return (pos.x >= -50.0f && pos.x <= 50.0f);
	}

	Vector3 GetPosition() const override {
		return m_position;
	}

	const AABB& GetAABB() const { return m_aabb; }
private:

	struct ShellContactCallback : public btCollisionWorld::ContactResultCallback {
		bool isHit = false;
		btCollisionObject* hitObject = nullptr;

		btScalar addSingleResult(btManifoldPoint& cp,
			const btCollisionObjectWrapper* colObj0, int partId0, int index0,
			const btCollisionObjectWrapper* colObj1, int partId1, int index1) override {
			isHit = true;
			hitObject = const_cast<btCollisionObject*>(colObj1->getCollisionObject());
			return 0;
		}
	};
	


	enum EnAnimationClip {		//アニメーション。
		enAnimationClip_TurtleShellIdle,
		enAnimationClip_Num



	};
	AnimationClip m_animationClips[enAnimationClip_Num];		//アニメーションクリップ。
	ModelRender m_modelRender;
	Vector3 m_position;
	Quaternion m_rotation;
	const float gravity = 30.0f;
	Vector3 m_moveSpeed;
	float m_jumpTimer = 0.0f;
	float m_directionChangeTimer = 0.0f;
	Player* m_player;
	FontRender* m_fontRender;
	TurtleShell* m_turtleshell;
	CollisionObject m_collision;
	CollisionObject m_topCollision;
	float m_speed = 500.0f;
	int TurtleShellState = 0;
	UI* m_ui;

	bool m_isDead = false;
	
	AABB m_aabb;
	int Scoreboard = 0;
	PhysicsGhostObject m_ghostObject;
	
	
	float m_CoolTimer = 0.0f;
	bool m_hasDamagedPlayer = true;
	Vector3 m_rollSpeed;
	bool m_isRolling = false; // ← 甲羅状態で転がすかどうか
	int m_stompCount = 0;
	float m_shellLifeTimer = 0.0f; // 甲羅の寿命タイマー
	bool m_pendingDelete = false;  // 削除フラグ
	nsK2Engine::CollisionObject m_collisionObject;
	bool m_isScoreAdded = false;
	bool m_isHeld = false;      // プレイヤーに持たれているか
	bool m_isThrown = false;      // 投げられた
	Player* m_holder = nullptr; // 持っているプレイヤー



	Vector2 m_limitX;
	Vector2 m_limitZ;

	
};

