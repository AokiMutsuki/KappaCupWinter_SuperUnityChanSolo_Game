#pragma once

class Player;
class UI;
class Game;
class LifeHeart : public IGameObject
{
public:
	LifeHeart();
	~LifeHeart();
	void Update();
	void SetPosition(const Vector3& pos);
	void SetState();
	void Render(RenderContext& renderContext);
	void SetVisible(bool isVisible);

private:
	SpriteRender m_spriteRender;
	Vector3 m_position;
	bool m_isVisible = true;

};

