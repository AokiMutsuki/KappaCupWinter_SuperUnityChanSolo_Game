#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "Loding.h"
#include "sound/SoundSource.h"

Title::Title()
{
	m_spriteRender.Init("Assets/Sprite/Title.DDS", 1920.0f,1100.0f);
}

Title::~Title()
{
	DeleteGO(m_bgm);

}

bool Title::Start()
{
	
	g_soundEngine->ResistWaveFileBank(0, "Assets/sound/TitleBGM.wav");

	m_bgm = NewGO<SoundSource>(0, "TitleBGM");
	m_bgm->Init(0);
	m_bgm->Play(true);

	return true;
}

void Title::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		m_loding = NewGO<Loding>(0, "loding");
	
	    
        DeleteGO(this);
	}
}

void Title::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}
