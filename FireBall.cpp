#include "stdafx.h"
#include "FireBall.h"
#include "Game.h"
#include "Slime.h"
#include "Turtleshell.h"
#include "Mutant.h"
#include "sound/SoundSource.h"

Fireball::Fireball()
{
}

Fireball::~Fireball()
{
    DeleteGO(m_bgm);

}

bool Fireball::Start()
{
    m_modelRender.Init("Assets/modelData/fireball.tkm");
    m_modelRender.SetScale(Vector3(4.0f, 4.0f, 4.0f));
    
    float radius = 30.0f;
    m_collision.CreateSphere(m_position, Quaternion::Identity, radius);
    m_collision.SetName("EnemyDamageObject");
    m_collision.SetIsEnable(true);
    m_collision.SetIsEnableAutoDelete(false);


    // ★ これを追加
    g_collisionObjectManager->AddCollisionObject(&m_collision);

    
    m_lifeTime = 1.0f;   // 例：1秒生きる
    return true;
}


void Fireball::Update()
{
    const float dt = g_gameTime->GetFrameDeltaTime();

    m_position += m_velocity * dt;
    m_modelRender.SetPosition(m_position);
    m_modelRender.Update();


    m_lifeTime -= dt;
    if (m_lifeTime <= 0.0f) {
        DeleteGO(this);
        return;
    }

    

    
    
   

    // ★ TurtleShell 全員と当たり判定
    auto turtleCols = g_collisionObjectManager->FindCollisionObjects("TurtleShellHit");
    for (auto turtleCol : turtleCols) {
        if (m_collision.IsHit(turtleCol)) {
            DeleteGO(this);
            return;
        }
    }

    // ★ Mutant 全員と当たり判定
    auto mutantCols = g_collisionObjectManager->FindCollisionObjects("MutantHit");
    for (auto mutantCol : mutantCols) {
        if (m_collision.IsHit(mutantCol)) {
            DeleteGO(this);
            return;
        }
    }



    m_collision.SetPosition(m_position);

}

void Fireball::Render(RenderContext& rc)
{
    m_modelRender.Draw(rc);
}

