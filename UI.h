#pragma once
#include "Level3DRender/LevelRender.h" 
#include <string>

class Player;
class LifeHeart;
class Game;
class UI : public IGameObject
{
public:
	UI();
	~UI();
	void NotifyKill();
	void Update();
	void Render(RenderContext& renderContext);
	void SetTimeText(const std::string& timeText);
	void SetScoreText(const std::string& scoreText); // スコア表示
	void SetPlayer(Player* player) { m_player = player; }
	void SetLifeText(const std::string& lifeText); // 残機表示
	void InitLifeUI(int maxLife);
	void SetLifeCount(int life);
	void SetVisible(bool isVisible);
	void SetScorePointer(int* scoreptr);




private:

	std::vector<Sprite> m_lifeSprites;
	bool m_isVisible = true; // 初期状態は表示
	Game* m_game = nullptr;
	


	std::string m_timeText;
	std::string m_scoreText;
	std::string m_scoredownText;
	std::string m_lifeText;
	FontRender m_timeFontRender;
	FontRender m_scoreFontRender;
	SpriteRender m_spriteRender;
	Player* m_player;
	Sprite m_heartBroken;
	Sprite m_heartNormal;
	LifeHeart* m_lifeheart;

	int m_killCount = 0;
	std::string m_killMessage; // 表示する撃破メッセージ
	float m_killMessageTimer = 0.0f; // 表示時間（秒）



	Texture m_heartFullTex;
	Texture m_heartEmptyTex;
	Texture m_heartBrokenTex;
	std::string m_prevTimeText;
	std::string m_prevScoreText;

	FontRender m_lifeFontRender;     // 残機表示用フォント
	std::string m_prevLifeText;      // 前回の残機テキスト
	int m_score = 0;
	int m_life = 3;
	int m_lifeCount = 3;
	int* m_scoreptr = nullptr;

	Font m_font; // UI.h に追加

	



	
};

