#pragma once
class Player;
class GameOver : public IGameObject
{
public:
	GameOver();
	~GameOver();
	void Update();
	void Render(RenderContext& renderContext);

private:
	SpriteRender m_spriteRender;
	Player* m_player;
};

