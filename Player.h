#pragma once

class UI;
class Game;
class Slime;
class Effect;
class GameOver;
class TurtleShell;
class Mutant;
class BossGround;

class Player : public IGameObject
{
public:
	Player();
	~Player();
	void Update();
	void Move();
	void Rotation();
	void ManageState();
	void PlayAnimation();
	void Render(RenderContext& renderContext);
	void JumpFromEnemy(); // 敵を踏んだときのジャンプ
	const Vector3& GetPosition() const;
	const Vector3& GetVelocity() const;
	void SetPosition(const Vector3& position);
	void Respawn(const Vector3& pos);
	void ApplyDamage(int amount);

	btRigidBody* GetRigidBody() const {
		return m_rigidBody;
	}

	CharacterController* GetCharacterController() {
		return &characterController;
	}

	btRigidBody* m_rigidBody = nullptr;
	float m_damageCooldown = 0.0f;   //クールダウンタイム

	Vector3 GetForward() const;


	CharacterController characterController;
	Vector3 m_moveSpeed;
	Quaternion rotation;
	ModelRender m_modelRender;
	Player* m_player;
	Vector3 m_position;
	Vector3 initialPosition;
	Slime* m_slime;
	TurtleShell* m_turtleshell;
	Mutant* m_mutant;
	btCollisionObject* m_btCollisionObject = nullptr;
	btCollisionObject* GetbtCollisionObject() const {
		return m_btCollisionObject;
	}

	const AABB& GetAABB() const { return m_aabb; }
	int GetLife() const;
	CollisionObject m_bodyCollision;

	enum EnAnimationClip {		//アニメーション。
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Jump,
		enAnimationClip_Run,
		enAnimationClip_Num
	};
	AnimationClip m_animationClips[enAnimationClip_Num];		//アニメーションクリップ。

	bool shouldDelete = false;
	Vector3 m_velocity;
	FontRender m_fontRender;
	Vector3 nDoubleJumped;
	bool canDoubleJump = false;
	bool hasDoubleJumped = false;
	bool isDashing = false;
	float DishSpeedMultiplier = 3.0f;
	int m_playerState = 0;
	int m_life = 30000;
	CollisionObject m_feetCollision;
	bool m_hasFallen = false;
	SoundSource* m_bgm;
	int Goal = 0;
	int GoalCount = 0;
	AABB m_aabb;
	bool jumpedFromEnemy = false;
	bool m_isHeld = false;        // プレイヤーに持たれている
	bool m_isThrown = false;      // 投げられた
	Player* m_holder = nullptr;   // 持っているプレイヤー


	float m_fireCooldown = 0.0f;        // 現在のクールタイム
	float m_fireCooldownMax = 0.02f;     // 0.02秒に1発撃てる


	Vector3 m_forward = Vector3(0.0f, 0.0f, 1.0f); // プレイヤーの前方向

	std::unique_ptr<BoxCollider> m_collider;

};

