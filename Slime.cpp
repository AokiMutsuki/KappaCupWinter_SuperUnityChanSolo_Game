#include "stdafx.h"
#include "Slime.h"
#include "Player.h"
#include <cstdlib>
#include <ctime>
#include "Game.h"
#include "sound/SoundSource.h"
#include "UI.h"

Slime::Slime()
{
    // モデル初期化
    m_modelRender.Init("Assets/modelData/slime.tkm");
    m_modelRender.SetScale(Vector3(3.0f, 3.0f, 3.0f));

    // 当たり判定用 CollisionObject（Box）
    {
        Vector3 boxSize(100.0f, 30.0f, 100.0f);
        m_collisionObject.CreateBox(m_position, Quaternion::Identity, boxSize);
        m_collisionObject.SetName("SlimeHit");
        m_collisionObject.SetIsEnable(true);
        m_collisionObject.SetIsEnableAutoDelete(false);
        m_collisionObject.SetTimeLimit(0.0f);   // 自動削除なし
    }
    // 踏み判定コリジョン（頭の上）
    Vector3 topSize(120.0f, 40.0f, 120.0f);
    Vector3 topPos = m_position + Vector3(0, 40, 0); // 頭の上に配置
    m_topCollision.CreateBox(topPos, Quaternion::Identity, topSize);
    m_topCollision.SetName("SlimeTop");
    m_topCollision.SetIsEnable(true);
    g_collisionObjectManager->AddCollisionObject(&m_topCollision);

    g_collisionObjectManager->AddCollisionObject(&m_collisionObject);

    m_isDead = false;
    m_hasDamagedPlayer = false;
    m_CoolTimer = 0.0f;
}

Slime::~Slime()
{
    // マネージャーから削除（登録している場合のみ）
    //g_collisionObjectManager->RemoveCollisionObject(&m_collisionObject);
    DeleteGO(m_bgm);
}

bool Slime::Start()
{
    g_soundEngine->ResistWaveFileBank(4, "Assets/sound/EnemyAttack.wav");

    SoundSource* se = NewGO<SoundSource>(0);
    se->Init(4);
    se->Play(false);

    return true;
}
void Slime::Update()
{
    const float dt = g_gameTime->GetFrameDeltaTime();

    // クールタイム処理（連続ダメージ防止）
    if (m_hasDamagedPlayer) {
        m_CoolTimer -= dt;
        if (m_CoolTimer <= 0.0f) {
            m_hasDamagedPlayer = false;
            m_CoolTimer = 0.0f;
        }
    }

    auto fireballs = g_collisionObjectManager->FindCollisionObjects("EnemyDamageObject");
    for (auto fb : fireballs) {
        if (m_collisionObject.IsHit(fb)) {   // ← 修正ポイント
            DeleteGO(this);   // Slime を倒す
            return;
        }
    }

    // 死亡中処理
    if (m_isDead) {
        m_deathTimer += dt;
        // ★ 死亡中は動かさない（落下しない）
        m_moveSpeed = Vector3::Zero;
        m_modelRender.SetPosition(m_position);
        m_modelRender.Update();

        return;
    }

    // プレイヤー取得
    Player* player = FindGO<Player>("player");

    // ★ 踏みつけ判定（IsHit）
    auto playerFeet = g_collisionObjectManager->FindCollisionObjects("PlayerFeet");
    for (auto pf : playerFeet) {
        if (m_topCollision.IsHit(pf)) {
         
            // プレイヤーを取得
            Player* player = FindGO<Player>("player");
            if (player) {
                // 上方向に跳ねさせる
                player->JumpFromEnemy(); 
            }

            // 踏まれた！
            m_isDead = true;
            m_modelRender.SetScale(Vector3(4.0f, 1.2f, 4.0f));
            m_deathTimer = 0.0f;
            m_deathDelay = 1.5f;

            g_soundEngine->ResistWaveFileBank(4, "Assets/sound/EnemyAttack.wav");

            SoundSource* se = NewGO<SoundSource>(0);
            se->Init(4);
            se->Play(false);

            // ★ スコア加算
            UI* ui = FindGO<UI>("ui");
            if (ui) ui->NotifyKill();


            return ;
        }
    }

    // 移動処理
    const float deltaTime = 8.0f / 60.0f;

    // ランダム方向変更
    m_directionChangeTimer -= deltaTime;
    if (m_directionChangeTimer <= 0.0f) {
       /* float dx = (std::rand() % 200 - 100) / 100.0f;
        float dz = (std::rand() % 200 - 100) / 100.0f;
        Vector3 dir(dx, 0.0f, dz);
        dir.Normalize();
        m_moveSpeed.x = dir.x * 70.0f;
        m_moveSpeed.z = dir.z * 70.0f;
        m_directionChangeTimer = 5.0f;*/
    }

    // ジャンプ
    m_jumpTimer -= deltaTime;
    if (m_jumpTimer <= 0.0f) {
        m_moveSpeed.y = 300.0f;
        m_jumpTimer = 15.0f;
    }

    // 重力
    m_moveSpeed.y -= gravity;

    // 位置更新
    m_position += m_moveSpeed * deltaTime;

    // 行動範囲の設定（名前で切り替え）
    if (m_name == "slime1" || m_name == "slime2" || m_name == "slime3") {
        m_limitX = Vector2(-4700.0f, -1500.0f);
        m_limitZ = Vector2(1100.0f, 4000.0f);
    }
    else if (m_name == "slime4" || m_name == "slime5") {
        m_limitX = Vector2(-15151.0f, -4978.0f);
        m_limitZ = Vector2(3090.0f, 7545.0f);
    }
    else if (m_name == "slime6" || m_name == "slime7") {
        m_limitX = Vector2(-24634.0f, -15843.0f);
        m_limitZ = Vector2(6344.0f, 13655.0f);
    }
    else if (m_name == "slime8") {
        m_limitX = Vector2(-5574.0f, 6830.0f);
        m_limitZ = Vector2(-1068.0f, 1995.0f);
    }

    // 境界チェック
    if (m_position.x < m_limitX.x) { m_position.x = m_limitX.x; m_moveSpeed.x *= -1.0f; }
    if (m_position.x > m_limitX.y) { m_position.x = m_limitX.y; m_moveSpeed.x *= -1.0f; }
    if (m_position.z < m_limitZ.x) { m_position.z = m_limitZ.x; m_moveSpeed.z *= -1.0f; }
    if (m_position.z > m_limitZ.y) { m_position.z = m_limitZ.y; m_moveSpeed.z *= -1.0f; }

    // 地面との当たり判定（簡易）
    if (m_position.y < 0.0f) {
        m_position.y = 0.0f;
        m_moveSpeed.y = 0.0f;
    }

    // プレイヤーとの接触でジャンプさせる（近接チェック）
    if (player) {
        const Vector3& playerPos = player->GetPosition();
        float dx = fabs(playerPos.x - m_position.x);
        float dz = fabs(playerPos.z - m_position.z);
        float dy = fabs(playerPos.y - m_position.y);
        bool isTouching = dx < 100.0f && dz < 100.0f && dy < 100.0f;


        if (isTouching) {
            player->JumpFromEnemy();

            if (!m_hasDamagedPlayer) {
                player->ApplyDamage(1);
                m_hasDamagedPlayer = true;
                m_CoolTimer = 1.0f;
            }
        }
    }
   
    // AABB 更新
    Vector3 pos = GetPosition();
    Vector3 min = pos - Vector3(150.0f, 150.0f, 150.0f);
    Vector3 max = pos + Vector3(150.0f, 150.0f, 150.0f);
    m_aabb.Init(max, min);

    // 見た目の向きを移動方向に合わせる
    SetRotation();

    // モデル更新
    m_modelRender.SetPosition(m_position);
    m_modelRender.Update();
    m_topCollision.SetPosition(m_position + Vector3(0, 40, 0));

    // CollisionObject の位置を Slime に同期
    m_collisionObject.SetPosition(m_position);
}

bool Slime::SetRotation()
{
    Vector3 dir(m_moveSpeed.x, 0.0f, m_moveSpeed.z);
    if (dir.LengthSq() > 0.01f) {
        float angle = std::atan2(dir.x, dir.z);
        Quaternion rot;
        rot.SetRotation(Vector3(0.0f, 1.0f, 0.0f), angle);
        m_modelRender.SetRotation(rot);
    }
    return true;
}

void Slime::ApplyDamage(int amount)
{
    DeleteGO(this);   // 一撃で倒す
}


bool Slime::CheckStomped(const Player& player)
{
    const Vector3& playerPos = player.GetPosition();
    float dx = fabs(playerPos.x - m_position.x);
    float dz = fabs(playerPos.z - m_position.z);
    bool isClose = dx < 10.0f && dz < 20.0f;
    float slimeTopY = m_position.y + 20.0f;
    bool isAbove = playerPos.y > slimeTopY;
    return isClose && isAbove;
}

void Slime::SetPosition(const Vector3& pos)
{
    m_position = pos;
    m_modelRender.SetPosition(m_position);
    m_collisionObject.SetPosition(m_position);
}

void Slime::Render(RenderContext& rc)
{
    m_modelRender.Draw(rc);
}



