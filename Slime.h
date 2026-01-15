#pragma once
#include "Enemy.h"

class Game;
class UI;
class Player;

class Slime : public Enemy
{
public:
    Slime();
    ~Slime();
    bool Start();
    void Update();
    void Render(RenderContext& renderContext);

    bool CheckStomped(const Player& player);
    bool SetRotation();

    bool IsScoreAdded() const { return m_scoreAdded; }
    void MarkScoreAdded() { m_scoreAdded = true; }
    void ApplyDamage(int amount);   // ★ 追加：ダメージ関数


    void SetPosition(const Vector3& pos);

    bool IsInDangerZone(const Vector3& pos) {
        return (pos.x >= -50.0f && pos.x <= 50.0f);
    }

    Vector3 GetPosition() const override {
        return m_position;
    }

    const AABB& GetAABB() const { return m_aabb; }

private:
    const float gravity = 30.0f;

    Quaternion      m_rotation;
    ModelRender     m_modelRender;
    Vector3         m_position;
    Vector3         m_moveSpeed;
    float           m_jumpTimer = 0.0f;
    float           m_directionChangeTimer = 0.0f;
    Vector3         m_moveMin;
    Vector3         m_moveMax;

    Player* m_player = nullptr;
    FontRender* m_fontRender = nullptr;
    UI* m_ui = nullptr;

    bool            m_scoreAdded = false;

    float           radius = 25.0f;
    float           height = 50.0f;
    AABB            m_aabb;
    bool            m_justDied = false;
    int             m_life = 1;
    CollisionObject m_collision;
    float           m_deathTimer = 0.0f;
    float           m_deathDelay = 0.5f;

    enum EnCollisionAttr {
        enCollisionAttr_Ground = 1 << 0,
        enCollisionAttr_Character = 1 << 1,
        enCollisionAttr_User = 1 << 2,
        enCollisionAttr_Enemy = 1 << 3
    };
    CollisionObject m_topCollision;      //（踏み判定用）

    Vector2         m_limitX;
    Vector2         m_limitZ;

    nsK2Engine::CollisionObject m_collisionObject;
    SoundSource* m_bgm;
    float           m_CoolTimer = 0.0f;
    bool            m_hasDamagedPlayer = false;
};





