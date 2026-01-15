#include "stdafx.h"
#include "BossGround.h"
#include "Player.h"
#include "GameClear.h"
#include "Game.h"
#include "Mutant.h"
#include "UI.h"
#include "GameCamera.h"
#include <sstream>
#include <iomanip>
#include <algorithm>
#include "GameOver.h"
#include "Slime.h"
#include "TurtleShell.h"
#include "LifeHeart.h"
#include "sound/SoundSource.h"

BossGround::BossGround() {
	m_modelRender.Init("Assets/modelData/bossground.tkm");
	m_modelRender.SetPosition(Vector3(0.0f, 0.0f, 0.0f));
	m_modelRender.SetScale(Vector3(3.0f, 3.0f, 3.0f));
	m_modelRender.Update();
	physicsStaticObject.CreateFromModel(m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());
}

BossGround::~BossGround() {
	// Startで生成したものを確実に削除
	DeleteGO(m_player);
	DeleteGO(m_ui);
	DeleteGO(m_gameCamera);
	DeleteGO(m_mutant);
	for (auto* heart : m_lifeHearts) DeleteGO(heart);
	m_lifeHearts.clear();
	for (auto* slime : m_slimes) DeleteGO(slime);
	m_slimes.clear();
	for (auto* turtleshell : m_turtleshells) DeleteGO(turtleshell);
	m_turtleshells.clear();
	DeleteGO(m_bgm);

}

bool BossGround::Start() {
	

	m_player = NewGO<Player>(0, "player");
	m_player->SetPosition(Vector3(-6000.0f, 100.0f, 300.0f));
	m_player->Start();

	for (int i = 0; i < 3; ++i) {
		auto* heart = NewGO<LifeHeart>(0, "lifeHeart");
		heart->SetPosition(Vector3(-800.0f + i * 60.0f, 400.0f, 0.0f));
		m_lifeHearts.push_back(heart);
	}

	m_gameCamera = NewGO<GameCamera>(0, "gameCamera");
	if (m_gameCamera) m_gameCamera->SetTarget(m_player);

	m_ui = NewGO<UI>(0, "ui");
	if (m_ui) {
		m_ui->SetPlayer(m_player);
		m_ui->SetScorePointer(&Scoreboard);
	}

	m_mutant = NewGO<Mutant>(0, "mutant");
    auto * slime8 = NewGO<Slime>(0, "slime8"); slime8->SetPosition({ 934.0f, 0.0f, 527.0f }); m_slimes.push_back(slime8);

	auto* ts4 = NewGO<TurtleShell>(0, "turtleshell4"); ts4->SetPosition({ -679.0f, 0.0f, - 824.0f }); m_turtleshells.push_back(ts4);
	auto* ts5 = NewGO<TurtleShell>(0, "turtleshell5"); ts5->SetPosition({ -409.0f, 0.0f,   638.0f }); m_turtleshells.push_back(ts5);
	auto* skyCube = NewGO<SkyCube>(0, "skycube");
	skyCube->SetScale(Vector3::One * 10000.0f);
	skyCube->SetType(enSkyCubeType_Night);

	g_soundEngine->ResistWaveFileBank(2, "Assets/sound/BossStage.wav");

	m_bgm = NewGO<SoundSource>(0, "bossBGM");
	m_bgm->Init(2);
	m_bgm->Play(true);


	return true;
}

void BossGround::Update() {
	if (!m_player || !m_ui) return; // 安全ガード

	m_timer += g_gameTime->GetFrameDeltaTime();
	int remainingTime = m_timeLimit - static_cast<int>(m_timer);

	// UI更新まとめ
	m_ui->SetTimeText(std::to_string(remainingTime));

	// スコアを5桁ゼロ埋めでUIに渡す
	std::ostringstream scoreOss;
	scoreOss << std::setw(5) << std::setfill('0') << Scoreboard;
	m_ui->SetScoreText(scoreOss.str());

	
	// ライフ表示更新
	int life = m_player->GetLife();
	for (int i = 0; i < static_cast<int>(m_lifeHearts.size()); ++i) {
		m_lifeHearts[i]->SetVisible(i < life);
	}
	//m_ui->SetLifeText(std::to_string(life));

	// 時間切れ
	if (remainingTime <= 0) {
		NewGO<GameOver>(0, "gameOver");
		DeleteGO(this);
		return;
	}

	// プレイヤー死亡
	if (life <= 0) {
		NewGO<GameOver>(0, "gameOver");
		DeleteGO(this);
		return;
	}

	// Mutant撃破
	if (m_mutant && m_mutant->IsDead()) {
		NewGO<GameClear>(0, "gameClear");
		DeleteGO(this);
		return;
	}

}

void BossGround::Render(RenderContext& rc) {
	m_modelRender.Draw(rc);
}


