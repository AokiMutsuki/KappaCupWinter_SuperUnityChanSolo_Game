#include "stdafx.h"
#include "Mutant.h"
#include "Game.h"
#include "Player.h"
#include <algorithm>

Mutant::Mutant()
{
    // ★ Mutant の初期位置を正しく設定
    m_position = Vector3(10000.0f, 0.0f, 2000.0f);

    // モデル初期化
    m_modelRender.Init("Assets/ModelData/Mutant.tkm");
    m_modelRender.SetScale(Vector3(5.0f, 5.0f, 5.0f));
    m_modelRender.SetPosition(m_position);

 

    // コリジョン
    Vector3 boxSize(100.0f, 100.0f, 100.0f);
    m_collisionObject.CreateBox(m_position, Quaternion::Identity, boxSize);
    m_collisionObject.SetName("MutantHit");
    m_collisionObject.SetIsEnable(true);
    m_collisionObject.SetIsEnableAutoDelete(false);

    // 踏み判定
    Vector3 topSize(120.0f, 40.0f, 120.0f);
    m_topCollision.CreateBox(m_position + Vector3(0, 40, 0), Quaternion::Identity, topSize);
    m_topCollision.SetName("MutantTop");
    m_topCollision.SetIsEnable(true);

    g_collisionObjectManager->AddCollisionObject(&m_collisionObject);
    g_collisionObjectManager->AddCollisionObject(&m_topCollision);
}

Mutant::~Mutant()
{
}

void Mutant::Update()
{
    const float dt = g_gameTime->GetFrameDeltaTime();

    // ★ Fireball 当たり判定
    auto fireballs = g_collisionObjectManager->FindCollisionObjects("Fireball");
    for (auto fb : fireballs) {
        if (m_collisionObject.IsHit(fb)) {
            m_hp -= 3;

            if (m_hp <= 0.0f) {
                m_isDead = true;
                m_deathTimer = 0.0f;
                m_deathDelay = 1.5f;

            }
            break;
        }
    }

    // ★ 死亡中処理（Slime と同じ）
    if (m_isDead) {
        m_deathTimer += dt;
        m_moveSpeed = Vector3::Zero;

        m_modelRender.SetPosition(m_position);
        m_modelRender.Update();
       

        if (m_deathTimer >= m_deathDelay) {
            DeleteGO(this);
        }
        return;
    }
    
    // プレイヤー取得
    Player* player = FindGO<Player>("player");
    


    // ★ 踏まれ判定
    auto playerFeet = g_collisionObjectManager->FindCollisionObjects("PlayerFeet");
    for (auto pf : playerFeet) {
        if (m_topCollision.IsHit(pf)) {
            
            m_hp -= 1;
            

            if (m_hp <= 0) {

                // ★ 踏まれた！
                m_isDead = true;
                m_modelRender.SetScale(Vector3(5.0f, 1.0f, 5.0f));
                m_deathTimer = 0.0f;
                m_deathDelay = 1.5f;

               // コリジョン位置更新
               m_collisionObject.SetPosition(m_position);

               return;

            }
        }
    }


    // ★ プレイヤー接触ダメージ（Slime と同じ構造）
    if (player) {
        const Vector3& pos = player->GetPosition();
        float dx = fabs(pos.x - m_position.x);
        float dy = fabs(pos.y - m_position.y);
        float dz = fabs(pos.z - m_position.z);

        if (dx < 100.0f && dy < 100.0f && dz < 100.0f) {
            if (!m_hasDamagedPlayer) {
                player->ApplyDamage(1);
                m_hasDamagedPlayer = true;
                m_CoolTimer = 1.0f;
            }
        }
    }

    // クールタイム処理
    if (m_hasDamagedPlayer) {
        m_CoolTimer -= dt;
        if (m_CoolTimer <= 0.0f) {
            m_hasDamagedPlayer = false;
            m_CoolTimer = 0.0f;
        }
    }

    // ★ 移動処理（元の Mutant の動きそのまま）
    const float moveDt = 2.0f / 60.0f;

    m_directionChangeTimer -= moveDt;
    if (m_directionChangeTimer <= 0.0f) {
        Vector3 dir((std::rand() % 200 - 100) / 100.0f, 0.0f,
            (std::rand() % 200 - 100) / 100.0f);
        dir.Normalize();
        m_moveSpeed.x = dir.x * 300.0f;
        m_moveSpeed.z = dir.z * 300.0f;
        m_directionChangeTimer = 5.0f;
    }

   
    m_position += m_moveSpeed * moveDt;

    // 地面
    if (m_position.x < 8133.0f) {
        m_position.x = 8133.0f;
        m_moveSpeed.x *= -1.0f;
    }
    else if (m_position.x > 12136.0f) {
        m_position.x = 12136.0f;
        m_moveSpeed.x *= -1.0f;
    }


    if (m_position.z < -2597.0f) {
        m_position.z = -2597.0f;
        m_moveSpeed.z *= -1.0f;
    }
    else if (m_position.z > 2425.0f) {
        m_position.z = 2425.0f;
        m_moveSpeed.z *= -1.0f;
    }
    // 地面との当たり判定
    
    if (m_position.y < 0.0f) {
        m_position.y = 0.0f;
        m_moveSpeed.y = 0.0f;
    }

   


    // モデル更新
    SetRotation();
    m_modelRender.SetPosition(m_position);
    m_modelRender.Update();

    // ★ コリジョン位置更新（Slime と同じ）
    m_collisionObject.SetPosition(m_position);
}



bool Mutant::SetRotation()
{
    Vector3 dir(m_moveSpeed.x, 0.0f, m_moveSpeed.z);
    if (dir.LengthSq() > 0.01f) {
        Quaternion rot;
        rot.SetRotation(Vector3(0.0f, 1.0f, 0.0f), atan2(dir.x, dir.z));
        m_modelRender.SetRotation(rot);
    }
    return true;
}
void Mutant::SetPosition(const Vector3& pos)
{
    m_position = pos;
    m_modelRender.SetPosition(m_position);
    m_collisionObject.SetPosition(m_position);
}
void Mutant::Render(RenderContext& rc)
{
    m_modelRender.Draw(rc);


    
}

