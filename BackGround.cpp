#include "stdafx.h"
#include "BackGround.h"
#include "Player.h"

BackGround::BackGround()
{
	m_modelRender.Init("Assets/modelData/ground.tkm");
	m_modelRender.Update();
	physicsStaticObject.CreateFromModel(m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());

	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
	

}

BackGround::~BackGround()
{

}

void BackGround::Update()
{
	
}

void BackGround::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}