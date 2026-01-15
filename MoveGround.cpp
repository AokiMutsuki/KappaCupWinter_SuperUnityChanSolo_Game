#include "stdafx.h"
#include "MoveGround.h"
#include "Player.h"
#include "BackGround.h"

MoveGround::MoveGround()
{
	m_modelRender.Init("Assets/modelData/moveground.tkm");
	

	//初期値
	m_velocity = Vector3(50.0f, 0.0f, 0.0f);
	m_range = 900.0f;
	m_elapsed = 0.0f;

	//物理ワールドを作成
	physicsStaticObject.Release(); // 旧物理オブジェクトを解放
	physicsStaticObject.CreateFromModel(m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());
	
}

MoveGround::~MoveGround()
{

}

bool MoveGround::Start()
{
	return true;
}

void MoveGround::Update()
{
	// 時間経過
	m_elapsed += g_gameTime->GetFrameDeltaTime();

	// sin波で往復運動
	float offset = sinf(m_elapsed) * m_range;
	
	// m_position を更新
	m_position = Vector3(-26500.0f, 200.0f, 11000.0f) + Vector3(offset, 0.0f, 0.0f);

	// モデル更新
	m_modelRender.SetPosition(m_position);
	m_modelRender.Update();

	// 物理床を再生成
	physicsStaticObject.Release();
	physicsStaticObject.CreateFromModel(m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());


}

void MoveGround::SetPosition(const Vector3& pos)
{
	m_position = pos;
	m_modelRender.SetPosition(m_position);
}

void MoveGround::Render(RenderContext&rc)
{
	m_modelRender.Draw(rc);
}

