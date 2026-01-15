#include "stdafx.h"
#include "GameOver.h"
#include "Game.h"
#include "Title.h"

GameOver::GameOver()
{
	m_spriteRender.Init("Assets/sprite/GameOver.DDS", 1980.0f, 1100.0f);
}

GameOver::~GameOver()
{

}

void GameOver::Update()
{
    // Yボタンでタイトル画面に戻る
    if (g_pad[0]->IsTrigger(enButtonA)) {
        NewGO<Title>(0, "Title");    // Titleクラスを生成
        DeleteGO(this);              // GameOver画面を削除
        return;
    }
    //}

    


}


void GameOver::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}