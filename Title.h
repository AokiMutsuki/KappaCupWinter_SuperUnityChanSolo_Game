#pragma once

class Game;
class Loding;
class Title : public IGameObject
{
public:
	Title();
	~Title();
	bool Start();
	void Update();
	void Render(RenderContext& renderContext);

private:
	SpriteRender m_spriteRender;
	Loding* m_loding;
	SoundSource* m_bgm;

};

