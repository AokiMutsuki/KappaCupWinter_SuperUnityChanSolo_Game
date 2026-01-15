#include "stdafx.h"
#include "GameCamera.h"
#include "Player.h"
#include <cmath>

void GameCamera::Init()
{

}

GameCamera::GameCamera()
{

}

GameCamera::~GameCamera()
{

}

bool GameCamera::Start()
{
	//注視点から視点までのベクトルを設定。
	m_toCameraPos.Set(0.0f, 200.0f, -550.0f);
	//プレイヤーのインスタンスを探す。
	m_player = FindGO<Player>("player");

	if (m_player == nullptr) {
		printf("playerが見つかりません");
		return false;
	}
	m_toCameraPosOld = m_player->GetPosition() + Vector3(0.0f, 200.0f, -550.0f);
	


	//カメラのニアクリップとファークリップを設定する。
	g_camera3D->SetNear(1.0f);
	g_camera3D->SetFar(120000.0f);

	return true;

}
void GameCamera::SetTarget(Player* player)
{
	m_player = player;
}

void GameCamera::Update()
{
	
	if (!m_player || m_player->IsDead()) {
		return; // 削除済みなら処理をスキップ
	}



	if (m_player == nullptr) {
		return; // プレイヤーが未設定なら何もしない
	}

   
	if (!m_player) return;

	Vector3 target = m_player->GetPosition();
	if (!IsValidVector(target)) return;



    target.y += 80.0f;
	
	Vector3 toCameraPosOld = m_toCameraPos;

	float x = g_pad[0]->GetRStickXF();
	float y = g_pad[0]->GetRStickYF();


	//Y軸周りの回転
	Quaternion qRot;
	qRot.SetRotationDeg(Vector3::AxisY, 1.3f * x);
	qRot.Apply(m_toCameraPos);
	//X軸周りの回転。
	Vector3 axisX;
	axisX.Cross(Vector3::AxisY, m_toCameraPos);
	axisX.Normalize();
	qRot.SetRotationDeg(axisX, 1.3f * y);
	qRot.Apply(m_toCameraPos);
	//カメラの回転の上限をチェックする。
	//注視点から視点までのベクトルを正規化する。
	//正規化すると、ベクトルの大きさが１になる。
	//大きさが１になるということは、ベクトルから強さがなくなり、方向のみの情報となるということ。
	Vector3 toPosDir = m_toCameraPos;
	toPosDir.Normalize();
	if (toPosDir.y < -0.2f || toPosDir.y > 0.9f) {
		//カメラが上向きすぎ。
		m_toCameraPos = toCameraPosOld;
	}
	
	if (m_toCameraPos.Length() < 0.001f) {
		m_toCameraPos.Set(0.0f, 200.0f, -550.0f); // 初期値に戻す
	}


	//視点を計算する。
	Vector3 pos = target + m_toCameraPos;
	//メインカメラに注視点と視点を設定する。
	g_camera3D->SetTarget(target);
	g_camera3D->SetPosition(pos);

	//カメラの更新。
	g_camera3D->Update();


}

