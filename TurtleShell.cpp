#include "stdafx.h"
#include "TurtleShell.h"
#include "UI.h"
#include "Game.h"
#include "Player.h"



TurtleShell::TurtleShell()
{
	m_modelRender.Init("Assets/ModelData/turtleShell.tkm");
	
    m_modelRender.SetScale(Vector3(3.0f, 3.0f, 3.0f));
    
    m_ui = FindGO<UI>("ui");

   
    m_hasDamagedPlayer = false;
    m_CoolTimer = 0.0f; // 初期化
   
    // ★ 当たり判定コリジョン
    Vector3 boxSize(100.0f, 100.0f, 100.0f);
    m_collisionObject.CreateBox(m_position, Quaternion::Identity, boxSize);
    m_collisionObject.SetName("TurtleShellHit");
    m_collisionObject.SetIsEnable(true);
    m_collisionObject.SetIsEnableAutoDelete(false);

    // ★ 踏み判定コリジョン（甲羅の上）
    Vector3 topSize(120.0f, 30.0f, 120.0f);
    Vector3 topPos = m_position + Vector3(0, 40, 0);

    m_topCollision.CreateBox(topPos, Quaternion::Identity, topSize);
    m_topCollision.SetName("TurtleShellTop");
    m_topCollision.SetIsEnable(true);
    m_topCollision.SetIsEnableAutoDelete(false);

    g_collisionObjectManager->AddCollisionObject(&m_topCollision);
    g_collisionObjectManager->AddCollisionObject(&m_collisionObject);

    // 状態初期化（あなたの元のコードのままでOK）
    m_isDead = false;

 
}

TurtleShell::~TurtleShell()
{
    ishit.Release();

}



void TurtleShell::Update()
{
    // 1) Player を先頭で取得（以降共通で使う）
    Player* player = FindGO<Player>("player");

   // 2) 当たり判定位置更新
   ishit.SetPosition(m_position);

   if (m_isDead) return;

   const float deltaTime = 8.0f / 60.0f;

   auto playerFeet = g_collisionObjectManager->FindCollisionObjects("PlayerFeet");
   for (auto pf : playerFeet) {
       if (m_topCollision.IsHit(pf)) {

           // ★ ここから踏まれた時の処理（甲羅化）を入れる

           if (m_isRolling) {
               // 甲羅状態で踏まれた → 2回目
               m_stompCount++;
               if (m_stompCount >= 2) {
                   m_isDead = true;
                   if (m_ui) m_ui->NotifyKill();
                   DeleteGO(this);
                   return;
               }

               // 2回目未満なら跳ね返すだけ
               player->JumpFromEnemy();
               return;
           }

           // ★ 通常状態で踏まれた → 甲羅化（1回目）
           m_stompCount++;
           m_isRolling = true;
           m_shellLifeTimer = 5.0f;

           Vector3 toPlayer = player->GetPosition() - m_position;
           Vector3 dir(toPlayer.x, 0.0f, toPlayer.z);
           if (dir.LengthSq() < 1e-2f) dir = Vector3(1, 0, 0);
           dir.Normalize();
           m_rollSpeed = dir * 100.0f;

           m_modelRender.SetScale(Vector3(1.8f, 1.8f, 2.8f));
           Quaternion rotY, rotX;
           rotY.SetRotation(Vector3(0, 1, 0), 3.14159f);
           rotX.SetRotation(Vector3(1, 0, 0), 3.14159f);
           m_modelRender.SetRotation(rotY * rotX);

           g_soundEngine->ResistWaveFileBank(4, "Assets/sound/EnemyAttack.wav");

           SoundSource* se = NewGO<SoundSource>(0);
           se->Init(4);
           se->Play(false);
           return;
       }
   }
   // ★ 甲羅状態で、まだ持たれていない場合 → 拾える
   if (m_isRolling && !m_isHeld) {
       auto playerBody = g_collisionObjectManager->FindCollisionObjects("Player");
       for (auto pb : playerBody) {
           if (m_collisionObject.IsHit(pb)) {

               // 拾う
               m_isHeld = true;
               m_holder = player;
               m_rollSpeed = Vector3::Zero; // 転がり停止
               return;
           }
       }
   }


        // 5) 甲羅ローリング挙動
        if (m_isRolling) {
            // 転がし処理：移動と回転
            m_position += m_rollSpeed * deltaTime;

            float angle = std::atan2(m_rollSpeed.x, m_rollSpeed.z);
            Quaternion rot;
            rot.SetRotation(Vector3(0.0f, 1.0f, 0.0f), angle);
            m_modelRender.SetRotation(rot);

           
            if (m_name == "turtleshell1" || m_name == "turtleshell2" || m_name == "turtleshell3") {
                m_limitX = Vector2(-4700.0f, -1500.0f);
                m_limitZ = Vector2(1100.0f, 4000.0f);
            }

            if (m_name == "turtleshell4" || m_name == "turtleshell5") {
                // X方向の行動範囲
                m_limitX = Vector2(-5574.0f, 6830.0f);
                // Z方向の行動範囲（小さい値から大きい値へ）
                m_limitZ = Vector2(-1068.0f, 1505.0f);
            }


            // 境界チェック
            if (m_position.x < m_limitX.x) { m_position.x = m_limitX.x; m_moveSpeed.x *= -1.0f; }
            if (m_position.x > m_limitX.y) { m_position.x = m_limitX.y; m_moveSpeed.x *= -1.0f; }
            if (m_position.z < m_limitZ.x) { m_position.z = m_limitZ.x; m_moveSpeed.z *= -1.0f; }
            if (m_position.z > m_limitZ.y) { m_position.z = m_limitZ.y; m_moveSpeed.z *= -1.0f; }

            // 地面拘束
            if (m_position.y < 0.0f) { m_position.y = 0.0f; m_moveSpeed.y = 0.0f; }

            // プレイヤー接触時の反応（甲羅中）
            if (player) {
                const Vector3& playerPos = player->GetPosition();
                float dx = fabs(playerPos.x - m_position.x);
                float dz = fabs(playerPos.z - m_position.z);
                float dy = fabs(playerPos.y - m_position.y);
                bool isTouching = dx < 50.0f && dz < 50.0f && dy < 50.0f;
                if (isTouching) {
                    player->JumpFromEnemy(); // バウンド演出
                    // 甲羅がプレイヤーにヒットしたら向き反転など
                    m_rollSpeed -= m_rollSpeed;
                }
            }

           
            //速度が十分小さくなったら解除
            if (m_rollSpeed.Length() < 50.0f) { m_isRolling = false; }

            // 視覚更新
            m_modelRender.SetPosition(m_position);
            m_modelRender.Update();
            return; // 甲羅中は通常挙動をスキップ
        }

        // 6) 通常挙動（非甲羅）
        // ランダム方向・ジャンプ・重力・移動など従来通り
        m_directionChangeTimer -= deltaTime;
        if (m_directionChangeTimer <= 0.0f) {
            float dx = (std::rand() % 200 - 100) / 100.0f;
            float dz = (std::rand() % 200 - 100) / 100.0f;
            Vector3 dir(dx, 0.0f, dz);
            dir.Normalize();
            m_moveSpeed.x = dir.x * 75.0f;
            m_moveSpeed.z = dir.z * 75.0f;
            m_directionChangeTimer = 5.0f;
        }
        m_jumpTimer -= deltaTime;
        if (m_jumpTimer <= 0.0f) { m_moveSpeed.y = 300.0f; m_jumpTimer = 30.0f; }
        m_moveSpeed.y -= 30.0f;
        m_position += m_moveSpeed * deltaTime;

        // 範囲制限（通常）
        if (m_position.x < -4700.0f) { m_position.x = -4700.0f; m_moveSpeed.x *= -1.0f; }
        if (m_position.x > -1500.0f) { m_position.x = -1500.0f; m_moveSpeed.x *= -1.0f; }
        if (m_position.z < 1100.0f) { m_position.z = 1100.0f;  m_moveSpeed.z *= -1.0f; }
        if (m_position.z > 4000.0f) { m_position.z = 4000.0f;  m_moveSpeed.z *= -1.0f; }
        if (m_position.y < 0.0f) { m_position.y = 0.0f;     m_moveSpeed.y = 0.0f; }

        // プレイヤー接触の軽い反応（通常時）
        if (player) {
            const Vector3& playerPos = player->GetPosition();
            float dx = fabs(playerPos.x - m_position.x);
            float dz = fabs(playerPos.z - m_position.z);
            float dy = fabs(playerPos.y - m_position.y);
            bool isTouching = dx < 10.0f && dz < 10.0f && dy < 10.0f;
            if (isTouching) {
                player->JumpFromEnemy();
                player->ApplyDamage(1);
                m_hasDamagedPlayer = true;
                m_CoolTimer = 3.0f; // 3秒間
            }
        }

        auto fireballs = g_collisionObjectManager->FindCollisionObjects("Fireball");
        for (auto fb : fireballs) {
            if (m_collision.IsHit(fb)) {
                DeleteGO(this);   // ← 一撃で倒す
                return;
            }
        }

        // ★ 持っている間はプレイヤーの前に固定
        if (m_isHeld && m_holder) {

            Vector3 forward = m_holder->GetForward();
            forward.y = 0;
            forward.Normalize();

            m_position = m_holder->GetPosition() + forward * 50.0f + Vector3(0, 30, 0);

            m_modelRender.SetPosition(m_position);
            m_topCollision.SetPosition(m_position + Vector3(0, 40, 0));
            m_collisionObject.SetPosition(m_position);

            return; // 持っている間は他の処理をしない
        }

        if (m_isHeld && m_holder) {
            if (g_pad[0]->IsTrigger(enButtonX)) {

                // 投げる
                m_isHeld = false;
                m_isThrown = true;

                Vector3 forward = m_holder->GetForward();
                forward.y = 0;
                forward.Normalize();

                m_rollSpeed = forward * 250.0f; // 投げた方向に高速転がし
                m_isRolling = true;
                m_holder = nullptr;
            }
        }


        // 見た目更新
        m_modelRender.SetPosition(m_position);
        SetRotation();
        m_modelRender.Update();
        m_topCollision.SetPosition(m_position + Vector3(0, 40, 0));

        // CollisionObject の位置を TurtleShell に同期
        m_collisionObject.SetPosition(m_position);


    
}




bool TurtleShell::CheckStomped(const Player& player)
{
    const Vector3& playerPos = player.GetPosition();
    const Vector3& playerVel = player.GetVelocity();
    // XZ面で近いかどうか（接触判定）
    float dx = fabs(playerPos.x - m_position.x);
    float dz = fabs(playerPos.z - m_position.z);
    bool isClose = dx < 10.0f && dz < 20.0f;
    // Y軸も近づいたならば接触反応とみなす
    float turtleTopY = m_position.y + 10.0f;
    bool isAbove = playerPos.y > turtleTopY;
    bool isDescending = playerVel.y < -10.0f;

    return isClose && isAbove ;
}

bool TurtleShell::SetRotation()
{

    // 向き変更処理
    Vector3 dir(m_moveSpeed.x, 0.0f, m_moveSpeed.z); // ← 移動方向ベクトル
    if (dir.LengthSq() > 0.01f) {
        float angle = std::atan2(dir.x, dir.z);
        Quaternion rot;
        rot.SetRotation(Vector3(0.0f, 1.0f, 0.0f), angle);
        m_modelRender.SetRotation(rot);
    }

    m_directionChangeTimer = 5.0f;

    
    return true;


}

void TurtleShell::SetPosition(const Vector3& pos)
{
    m_position = pos;
    m_modelRender.SetPosition(m_position);

}


void TurtleShell::Render(RenderContext&rc)
{
	m_modelRender.Draw(rc);
}