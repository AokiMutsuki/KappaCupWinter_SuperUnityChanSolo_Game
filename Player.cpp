#include "stdafx.h"
#include "Player.h"
#include "Game.h"
#include "UI.h"
#include "Slime.h"
#include "GameOver.h"
#include "TurtleShell.h"
#include "Mutant.h"
#include "FireBall.h"


namespace
{
	const Vector3 COLLISION_OFFSET_BODY = { 0.0f, 40.0f, 0.0f };
	const Vector3 COLLISION_OFFSET_FEET = { 0.0f, -50.0f, 0.0f };
}


Player::Player()
{
	m_animationClips[enAnimationClip_Idle].Load("Assets/animData/idle.tka");
	m_animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Walk].Load("Assets/animData/walk.tka");
	m_animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Jump].Load("Assets/animData/jump.tka");
	m_animationClips[enAnimationClip_Jump].SetLoopFlag(false);
	m_animationClips[enAnimationClip_Run].Load("Assets/animData/run.tka");
	m_animationClips[enAnimationClip_Run].SetLoopFlag(true);

	m_modelRender.Init("Assets/modelData/unityChan.tkm", m_animationClips, enAnimationClip_Num, enModelUpAxisY);
	m_modelRender.SetScale(Vector3(1.5f, 1.5f, 1.5f));
	characterController.Init(25.0f, 75.0f, m_position);

	initialPosition = m_position;

	// ★ 足元コリジョン作成
	Vector3 feetSize(30.0f, 10.0f, 30.0f);
	Vector3 feetPos = m_position + Vector3(0, -50, 0);  // 足元あたり

	m_feetCollision.CreateBox(feetPos, Quaternion::Identity, feetSize);
	m_feetCollision.SetName("PlayerFeet");
	m_feetCollision.SetIsEnable(true);
	m_feetCollision.SetIsEnableAutoDelete(false);

	g_collisionObjectManager->AddCollisionObject(&m_feetCollision);

	// ★ 体コリジョン作成
	Vector3 bodySize(40.0f, 80.0f, 40.0f);   // プレイヤーの体の大きさ
	Vector3 bodyPos = m_position + Vector3(0, 40, 0); // プレイヤーの中心あたり

	m_bodyCollision.CreateBox(bodyPos, Quaternion::Identity, bodySize);
	m_bodyCollision.SetName("PlayerBody");
	m_bodyCollision.SetIsEnable(true);
	m_bodyCollision.SetIsEnableAutoDelete(false);

	g_collisionObjectManager->AddCollisionObject(&m_bodyCollision);


}

Player::~Player()
{
	DeleteGO(m_bgm);

}

void Player::Update()
{
	Move();

	Rotation();

	ManageState();

	PlayAnimation();

	m_modelRender.Update();

	//残機の処理
	if (m_position.y < -500.0f) {
		ApplyDamage(1); // ← ライフ減少処理を統一
		if (m_life > 0) {
			m_position = initialPosition;
			characterController.SetPosition(m_position);
			m_moveSpeed = Vector3(0.0f, 0.0f, 0.0f);
			hasDoubleJumped = false;
			canDoubleJump = true;
		}
		else {
			shouldDelete = true;
			std::printf("GameOver");
		}
	}

	if (m_damageCooldown > 0.0f) {
		m_damageCooldown -= g_gameTime->GetFrameDeltaTime();
	}

	//ファイアボール発射
	if (g_pad[0]->IsTrigger(enButtonB)) {
		Fireball* fb = NewGO<Fireball>(0, "fireball");

		// ★ Fire SE
		g_soundEngine->ResistWaveFileBank(3, "Assets/sound/Fire.wav");

		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(3);
		se->Play(false);


		Vector3 spawnPos = m_position;
		spawnPos.y += 50.0f;        // 胸の高さ
		spawnPos += m_forward * 80; 

		fb->SetPosition(spawnPos);

		Vector3 dir = m_forward;
		dir.Normalize();
		fb->SetVelocity(dir * 100.0f);
	}
	
	m_bodyCollision.SetPosition(m_position + COLLISION_OFFSET_BODY);
	m_feetCollision.SetPosition(m_position + COLLISION_OFFSET_FEET);
	
}

void Player::ApplyDamage(int amount)
{
	if (m_damageCooldown > 0.0f) return;  // クールタイム中は無敵

	m_life -= amount;
	if (m_life < 0) m_life = 0;

	m_damageCooldown = 1.0f;  // 1秒間無敵
}


void Player::Respawn(const Vector3& pos) {
	m_position = pos;
	characterController.SetPosition(m_position); // 物理的な位置も更新
	m_moveSpeed = Vector3::Zero;
	hasDoubleJumped = false;
	canDoubleJump = true;
}

void Player::Move()
{
	//座標を絵描きさんに教える
	m_moveSpeed.x = 0.0f;
	m_moveSpeed.z = 0.0f;

	Vector3 stickL;
	stickL.x = g_pad[0]->GetLStickXF();
	stickL.y = g_pad[0]->GetLStickYF();

	Vector3 forward = g_camera3D->GetForward();
	Vector3 right = g_camera3D->GetRight();

	
	forward.y = 0.0f;
	right.y = 0.0f;
	
	isDashing = g_pad[0]->IsPress(enButtonY);

	float moveSpeedBase = isDashing ? 450.0f : 150.0f;  /// ダッシュ中は移動速度を450、通常時は150に設定（カメラ方向ベースの移動速度）

	right *= stickL.x * moveSpeedBase;
	forward *= stickL.y * moveSpeedBase;

	m_moveSpeed += right + forward;

	if (characterController.IsOnGround())
	{

		// 地面にいる場合：ジャンプ可能状態にリセット
		m_moveSpeed.y = 0.0f;
		hasDoubleJumped = false;
		canDoubleJump = true;

		// Aボタンが押されたら通常ジャンプ（ジャンプ力 : 700）
		if (canDoubleJump && !hasDoubleJumped && g_pad[0]->IsTrigger(enButtonA))
		{
			m_moveSpeed.y = 700.0f;

		}

	}

	else
	{
		// 空中にいる場合：重力を適用（加速度：-30.5）
		//m_moveSpeed.y -= 30.5f;

		// ダブルジャンプ可能なら、Aボタンで空中ジャンプ（ジャンプ力：900）
		if (canDoubleJump && !hasDoubleJumped && g_pad[0]->IsTrigger(enButtonA))
		{
			m_moveSpeed.y = 900.0f;
			hasDoubleJumped = true;
			canDoubleJump = false;

		}

	}
	m_position = characterController.Execute(m_moveSpeed, 3.0f / 60.0f);

	

	m_modelRender.SetPosition(m_position);
}

void Player::Rotation()
{
	
	if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	{
		rotation.SetRotationYFromDirectionXZ(m_moveSpeed);
		m_modelRender.SetRotation(rotation);

		// ★ プレイヤーの向きを更新
		m_forward = m_moveSpeed;
		m_forward.y = 0;       // 上下は無視
		m_forward.Normalize(); // 正規化
	}

}

void Player::JumpFromEnemy()
{
	jumpedFromEnemy = true;      // ← 踏んだ直後フラグ
	m_velocity.y = 600.0f;   // ← ジャンプ力（調整OK）

	// 二段ジャンプをリセットしたいなら
	hasDoubleJumped = false;
	canDoubleJump = true;
}

void Player::SetPosition(const Vector3& position)
{
	m_position = position;
	characterController.SetPosition(m_position);
}
void Player::ManageState()
{
	//地面に付いていなかったら。
	if (characterController.IsOnGround() == false)
	{
		//ステートを1(ジャンプ中)にする。
		m_playerState = 1;
	}
	
		if (!characterController.IsOnGround()) {
			// 空中にいる
			m_playerState = hasDoubleJumped ? 3 : 1;
			return;
		}


		if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
		{
			m_playerState = isDashing ? 4 : 2;
		}
		else
		{
			m_playerState = 0;
		}

	//地面に付いていたら。
	//xかzの移動速度があったら(スティックの入力があったら)。
	if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	{
		//ステートを2(歩き)にする。
		m_playerState = 2;
	}
	//xとzの移動速度が無かったら(スティックの入力が無かったら)。
	else
	{
		//ステートを0(待機)にする。
		m_playerState = 0;
	}

	if (isDashing) {

		m_playerState = 4; // ダッシュ状態
	}
}


int Player::GetLife() const
{
	return m_life;
}

const Vector3& Player::GetPosition() const {
	
	return m_position;
}

const Vector3& Player::GetVelocity() const {
	return m_velocity;
}

Vector3 Player::GetForward() const
{
	// rotation から forward ベクトルを作る
	
	Vector3 forward(0, 0, 1);   // Z を基準にする
	rotation.Apply(forward);   
	forward.y = 0;              // 水平成分だけ使う
	forward.Normalize();
	return forward;



	
}

void Player::PlayAnimation()
{
	//switch文。
	switch (m_playerState) {
		//プレイヤーステートが0(待機)だったら。
	case 0:
		//待機アニメーションを再生する。
		m_modelRender.PlayAnimation(enAnimationClip_Idle);
		break;
		//プレイヤーステートが1(ジャンプ中)だったら。
	case 1:
		//ジャンプアニメーションを再生する。
		m_modelRender.PlayAnimation(enAnimationClip_Jump);
		break;
		//プレイヤーステートが2(歩き)だったら。
	case 2:
		//歩きアニメーションを再生する。
		m_modelRender.PlayAnimation(enAnimationClip_Walk);
		break;
	case 3:
		// 二段ジャンプアニメーション（別途用意していれば）
		m_modelRender.PlayAnimation(enAnimationClip_Jump);
		break;
	case 4:
		m_modelRender.PlayAnimation(enAnimationClip_Run);
		break;
	}
}

void Player::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);

	////表示する座標を設定する。
	//wchar_t bu[129];
	//constexpr size_t kFontBufferSize = 129;
	//m_fontRender.SetPosition({ -600.0f,100.0f,0.0f });
	////表示する色を設定する。
	//m_fontRender.SetColor(g_vec4White);
	//// プレイヤーの座標を取得
	//Vector3 pos = m_position;
	//// 座標を文字列に変換   
	//swprintf(bu, 129, L"Player Pos: X=%.1f Y=%.1f Z=%.1f", pos.x, pos.y, pos.z);
	//// テキストをセット
	//m_fontRender.SetText(bu);
	//// フォント描画
	//m_fontRender.Draw(rc);
}