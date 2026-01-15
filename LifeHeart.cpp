#include "stdafx.h"
#include "LifeHeart.h"
#include "Player.h"
#include "UI.h"
#include "Game.h"




LifeHeart::LifeHeart()
{
	m_spriteRender.Init("Assets/sprite/Heart.DDS", 50, 50);
	m_position.Set(-1600.0f, 500.0f, 0.0f);
	m_spriteRender.SetPosition(m_position);
	
	


}

LifeHeart::~LifeHeart()
{

}

void LifeHeart::Update()
{
	
	m_spriteRender.Update();
}

void LifeHeart::SetVisible(bool isVisible)
{
	m_isVisible = isVisible;

}

void LifeHeart::SetState()
{
	
	
}
void LifeHeart::SetPosition(const Vector3& pos)
{
	m_position = pos;
	m_spriteRender.SetPosition(pos);

}


void LifeHeart::Render(RenderContext& rc)
{
	if (!m_isVisible) return;
	m_spriteRender.Draw(rc);
}