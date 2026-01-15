#include "stdafx.h"
#include "GameClear.h"
#include "Game.h"
#include "Player.h"
#include "Title.h"
#include "GoalPoint.h"
#include "BossGround.h"



GameClear::GameClear()
{
	m_spriteRender.Init("Assets/sprite/GameClear.DDS", 1980.0f, 1100.0f);
}

GameClear::~GameClear()
{

}

void GameClear::Update()
{
	//Yボタンが押されたら。
	if (!g_pad.empty() && g_pad[0] != nullptr && g_pad[0]->IsTrigger(enButtonA))
	{
		//タイトルのオブジェクトを作る。
		NewGO<Title>(0, "Title");
		//自身を削除する。
		DeleteGO(this);
	}

	m_timer = g_gameTime->GetFrameDeltaTime();

	if (m_timer >= 3.0f) {
		NewGO<BossGround>(0, "bossground"); // ← 再生成
		DeleteGO(this);
	}



}

void GameClear::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}