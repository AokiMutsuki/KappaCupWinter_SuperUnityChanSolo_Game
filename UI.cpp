#include "stdafx.h"
#include "UI.h"
#include "Game.h"
#include "Player.h"
#include "LifeHeart.h"
#include "Slime.h"
#include "TurtleShell.h"
#include "Mutant.h"
#include <iomanip>
#include <sstream>



UI::UI()
{



}

UI::~UI()
{

}


void UI:: Update()
{

    if (!m_isVisible || !m_game) return;
    
   


}

void UI::SetScorePointer(int* scoreptr)
{
    m_scoreptr = scoreptr;
}
void UI::SetVisible(bool isVisible)
{
    m_isVisible = isVisible;

    
}


void UI::NotifyKill()
{
    m_killCount++;
    m_score += 100; // 1体につき100点加算
    printf("Score: %d\n",m_score);
    
}



void UI::SetTimeText(const std::string& timeText)
{
    // std::string → wchar_t* に変換
  
    if (timeText != m_prevTimeText) {
        m_prevTimeText = timeText;
        std::wstring wtext(timeText.begin(), timeText.end());
        m_timeFontRender.SetText(wtext.c_str());
    }

}

void UI::SetScoreText(const std::string& scoreText)
{
    // std::strig -> wchar_t* に変換
 
    if (scoreText != m_prevScoreText) {
        m_prevScoreText = scoreText;
        std::wstring wtext(scoreText.begin(), scoreText.end());
        m_scoreFontRender.SetText(wtext.c_str());
    }


     
}


void UI::SetLifeCount(int life)
{
    m_lifeCount = life;
}



void UI::SetLifeText(const std::string& lifeText)
{
    if (lifeText != m_prevLifeText) {
        m_prevLifeText = lifeText;
        std::wstring wtext(lifeText.begin(), lifeText.end());
        m_lifeFontRender.SetText(wtext.c_str());
    }


}
void UI::InitLifeUI(int maxLife)
{
   
}

void UI::Render(RenderContext&rc)
{
	
   
    // タイマー表示
    m_timeFontRender.SetPosition(Vector3(800.0f, 500.0f, 150.0f));
    m_timeFontRender.SetScale(1.0f);
    m_timeFontRender.SetColor(1.0f, 0.0f, 1.0f, 1.0f);
    m_timeFontRender.Draw(rc);

    // スコア表示
    m_scoreFontRender.SetPosition(Vector3(800.0f, 450.0f, 150.0f)); 
    m_scoreFontRender.SetScale(1.0f);
    m_scoreFontRender.SetColor(1.0f, 1.0f, 0.0f, 1.0f);
    m_scoreFontRender.Draw(rc);

   
    // 残機表示
    m_lifeFontRender.SetPosition(Vector3(-850.0f, 450.0f, 150.0f)); // 表示位置は調整可
    m_lifeFontRender.SetScale(1.0f);
    m_lifeFontRender.SetColor(1.0f, 1.0f, 1.0f, 0.0f);
    m_lifeFontRender.Draw(rc);


    wchar_t text[32];
    swprintf(text, 32, L"SCORE: %d", m_score);
  
    // 残機アイコン描画
    for (int i = 0; i < m_lifeCount && i < m_lifeSprites.size(); ++i) {
        m_lifeSprites[i].Draw(rc);
    }

}

