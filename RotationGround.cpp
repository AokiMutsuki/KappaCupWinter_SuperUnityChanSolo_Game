#include "stdafx.h"
#include "RotationGround.h"
#include "Game.h"
#include "Player.h"
#include "BackGround.h"


RotationGround::RotationGround()
{
	m_modelRender.Init("Assets/modelData/Rotationground.tkm");
	m_modelRender.SetScale(Vector3(2.0f, 2.0f, 2.0f));


	//初期値
	m_rotate = Vector3(50.0f, 0.0f, 0.0f);
	m_rot = 100.0f;
	m_elapsed = 0.0f;

	//物理ワールドを作成
	physicsStaticObject.Release(); // 旧物理オブジェクトを解放
	physicsStaticObject.CreateFromModel(m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());

}

RotationGround::~RotationGround()
{

}

void RotationGround::Update()
{
	m_elapsed += g_gameTime->GetFrameDeltaTime();

	// sin波で角度を生成（度数指定）
	float angleDeg = sinf(m_elapsed) * m_rot;

	// クォータニオンを生成（度数指定版を利用）
	rotation.SetRotationDegY(angleDeg);

	// モデルに適用
	m_modelRender.SetRotation(rotation);
	m_modelRender.Update();

	// 物理床を再生成
	physicsStaticObject.Release();
	physicsStaticObject.CreateFromModel(m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());


}

void RotationGround::SetRotation()
{
	
	float angleDeg = sinf(m_elapsed) * m_rot;

	// Y軸周りの回転クォータニオンを生成
	rotation.SetRotationDeg(Vector3::AxisY, angleDeg);



}

void RotationGround::SetPosition(const Vector3& pos)
{
	// モデルの位置を更新
	m_modelRender.SetPosition(pos);
	m_modelRender.Update();

	// 物理床も再生成して位置を反映
	physicsStaticObject.Release();
	physicsStaticObject.CreateFromModel(m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());
}


void RotationGround::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}