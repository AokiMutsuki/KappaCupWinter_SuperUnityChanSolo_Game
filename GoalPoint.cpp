#include "stdafx.h"
#include "GoalPoint.h"
#include "Game.h"
#include "GameClear.h"
#include "Player.h"

GoalPoint::GoalPoint()
{
	m_modelRender.Init("Assets/modelData/goal.tkm");
    m_position.Set(-28451.0f, 200.0f, 13723.0f);
    m_modelRender.SetPosition(m_position);
    // スケールを3倍にする（X,Y,Z方向すべて）
    m_modelRender.SetScale(Vector3(1.0f, 7.0f, 1.0f));
    
}

GoalPoint::~GoalPoint()
{

}

void GoalPoint::Update()
{
   

    m_modelRender.SetPosition(m_position);
	m_modelRender.Update();

	
}

void GoalPoint::SetPosition(const Vector3& pos)
{
    m_position = pos;
    m_modelRender.SetPosition(pos); // モデルに反映

}

void GoalPoint::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}