#pragma once

class Game;
class Loding : public IGameObject
{
public:
	Loding();
	~Loding();
	bool Start();
	void Update();
	void FadeManager();
	void SetPosition(const Vector3& pos);
	void Render(RenderContext& renderContext);

private:

	std::future<void> loadTask;
	SpriteRender m_spriteRender;
	SpriteRender m_logospriteRender;

	enum EnFadeState {
		FadeIn,
		FadeOut
	};

	EnFadeState m_fadeState = FadeIn;
	float m_alpha = 1.0f;


};

