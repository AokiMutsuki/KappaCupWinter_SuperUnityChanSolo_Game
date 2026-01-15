#pragma once
#include <memory>
#include <string>
#include "k2EngineLow.h"
#include "btBulletDynamicsCommon.h"

class Enemy : public nsK2EngineLow::IGameObject
{
private:
    int m_health = 30;

protected:
    std::unique_ptr<btCollisionShape> m_shape;
    btRigidBody* m_rigidBody = nullptr;
    // ★ ここの m_isDead は消す（IGameObject にあるから）
    // bool m_isDead = false;

public:
    Enemy();
    virtual ~Enemy();
    virtual Vector3 GetPosition() const = 0;

    virtual void CreateCollider(float radius, float height) {
        m_shape = std::make_unique<btCapsuleShape>(radius, height * 0.5f);
    }
    PhysicsGhostObject ishit;
    // ★ ここの m_name も消す（IGameObject にあるから）
    // std::string m_name;

private:
    
    PhysicsGhostObject& GetHitBox() { return ishit; }
    const PhysicsGhostObject& GetHitBox() const { return ishit; }

    btCollisionShape* GetBody() const {
        return m_shape.get();
    }
private:

};
