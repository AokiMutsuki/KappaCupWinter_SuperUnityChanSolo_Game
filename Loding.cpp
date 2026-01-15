#include "stdafx.h"
#include "Loding.h"
#include <future>
#include "Game.h"

Loding::Loding()
{
	m_spriteRender.Init("Assets/sprite/Loding.DDS", 1980.0f, 1080.0f);
	m_logospriteRender.Init("Assets/sprite/Lodingtitle.DDS", 600.0f, 200.0f);
	m_logospriteRender.SetPosition(Vector3(0.0f, -400.0f, 0.0f));
	m_spriteRender.SetPosition(Vector3(0.0f, 0.0f, 0.0f));
	m_spriteRender.Update();
	m_logospriteRender.Update();


	//非同期で重い処理を実行.
	loadTask = std::async(std::launch::async, []() {

		std::this_thread::sleep_for(std::chrono::seconds(5));
	});

}

Loding::~Loding()
{

}

bool Loding::Start()
{
	return true;
}

void Loding::Update()
{
	if (loadTask.valid()) {
		//非同期タスクが完了したか確認
		auto status = loadTask.wait_for(std::chrono::seconds(0));
		if (status == std::future_status::ready) {
			//タスク完了
			loadTask.get();//例外があればここでスローされる

			NewGO<Game>(0);
			//削除処理
			DeleteGO(this);

		}
	}

	FadeManager();
	m_spriteRender.Update();
	m_logospriteRender.Update();
	
}

void Loding::FadeManager()
{

	switch (m_fadeState)
	{
	case FadeOut:
		m_alpha -= 0.5f * g_gameTime->GetFrameDeltaTime();
		//もしフェードアウトが完了したら
		if (m_alpha <= 0.0f)
		{
			m_alpha = 0.0f;
			m_fadeState = FadeIn;
		}
		break;

	case FadeIn:
		m_alpha += 0.5f * g_gameTime->GetFrameDeltaTime();
		//もしフェードインが完了したら
		if (m_alpha >= 1.0f)
		{
			m_alpha = 1.0f;
			m_fadeState = FadeOut;
		}
		break;
	}
}

void Loding::SetPosition(const Vector3& pos)
{

}

void Loding::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);

	if (m_alpha > 0.0f)
	{

		m_logospriteRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, m_alpha));
		m_logospriteRender.Draw(rc);
	}
	
	
}