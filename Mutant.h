#pragma once
#include "Enemy.h"
class Game;
class UI;
class Player;


class Mutant :  public Enemy
{
public:
	Mutant();
	~Mutant();
	void Update();
	void Render(RenderContext& rc);
	bool IsDead() const { return m_isDead; }
	bool IsScoreAdded() const { return m_scoreAdded; }
	void MarkScoreAdded() { m_scoreAdded = true; }
	bool SetRotation();
    void SetPosition(const Vector3& pos);
    bool IsInDangerZone(const Vector3& pos) {
        return (pos.x >= -50.0f && pos.x <= 50.0f);
    }
    Vector3 GetPosition() const override {
        return m_position;
    }


private:
	ModelRender m_modelRender;
	Vector3 m_position;
	bool m_isDead = false;
	bool m_scoreAdded = false;
    const float gravity = 30.0f;
    float           m_deathTimer = 0.0f;
    float           m_deathDelay = 0.5f;
    Quaternion m_rotation;
    Vector3 m_moveSpeed;
    float m_jumpTimer = 0.0f;
    float m_directionChangeTimer = 0.0f;
    nsK2Engine::CollisionObject m_collisionObject;
    CollisionObject m_topCollision;
    Player* m_player;
    FontRender* m_fontRender;
    UI* m_ui;
    SpriteRender m_spriteRender;
   
    float m_maxHP = 20.0f;
    float m_hp = 20.0f;
    



    Mutant* m_mutant;
    bool player = true;


   
    int m_stompCount = 0;
    bool m_hasDamagedPlayer = false;
    float m_CoolTimer = 0.0f; // 初期化

};

