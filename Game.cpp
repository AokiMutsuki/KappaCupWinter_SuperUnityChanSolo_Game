#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "BackGround.h"
#include "GameCamera.h"
#include "UI.h"
#include <iomanip>
#include <sstream>
#include "Slime.h"
#include "TurtleShell.h"
#include "GameOver.h"
#include "GoalPoint.h"
#include "LifeHeart.h"
#include "BossGround.h"
#include <vector>
#include "sound/SoundSource.h"
#include "Loding.h"
#include "MoveGround.h"
#include "RotationGround.h"
#include "FireBall.h"

Game::Game()
{
    m_isGameEnded = false;
    m_timer = 0.0f;

    m_player = NewGO<Player>(0, "player");

    
    
    for (int i = 0; i < 3; ++i) {
        auto* heart = NewGO<LifeHeart>(0, "lifeHeart");
        heart->SetPosition(Vector3(-800.0f + i * 60.0f, 400.0f, 0.0f));
        m_lifeHearts.push_back(heart);
    }

    m_moveGround = NewGO<MoveGround>(0, "moveground");
    m_gameCamera = NewGO<GameCamera>(0, "gameCamera");
    m_ui = NewGO<UI>(0, "ui");

    auto* rotationGround1 = NewGO<RotationGround>(0, "rotationground1"); rotationGround1->SetPosition({ -28500.0f, 200.0f, 11000.0f }); m_rotationgrounds.push_back(rotationGround1);

    auto* rotationGround2 = NewGO<RotationGround>(0, "rotationground2"); rotationGround2->SetPosition({ -28500.0f, 200.0f, 13700.0f }); m_rotationgrounds.push_back(rotationGround2);

    // 敵生成
    auto* slime1 = NewGO<Slime>(0, "slime1"); slime1->SetPosition({ -2400.0f, 0.0f, 2400.0f }); m_slimes.push_back(slime1);
    auto* slime2 = NewGO<Slime>(0, "slime2"); slime2->SetPosition({ -2800.0f, 0.0f, 2600.0f }); m_slimes.push_back(slime2);
    auto* slime3 = NewGO<Slime>(0, "slime3"); slime3->SetPosition({ -1900.0f, 0.0f, 2300.0f }); m_slimes.push_back(slime3);
    auto* slime4 = NewGO<Slime>(0, "slime4"); slime4->SetPosition({ -6000.0f, 0.0f, 5000.0f }); m_slimes.push_back(slime4);
    auto* slime5 = NewGO<Slime>(0, "slime5"); slime5->SetPosition({ -5600.0f, 0.0f, 4050.0f }); m_slimes.push_back(slime5);
    auto* slime6 = NewGO<Slime>(0, "slime6"); slime6->SetPosition({ -20600.0f, 0.0f, 8000.0f }); m_slimes.push_back(slime6);
    auto* slime7 = NewGO<Slime>(0, "slime7"); slime7->SetPosition({ -20200.0f, 0.0f, 9000.0f }); m_slimes.push_back(slime7);

    auto* ts1 = NewGO<TurtleShell>(0, "turtleshell1"); ts1->SetPosition({ -2250.0f, 0.0f, 2550.0f }); m_turtleshells.push_back(ts1);
    auto* ts2 = NewGO<TurtleShell>(0, "turtleshell2"); ts2->SetPosition({ -3393.0f, 0.0f, 1553.0f }); m_turtleshells.push_back(ts2);
    auto* ts3 = NewGO<TurtleShell>(0, "turtleshell3"); ts3->SetPosition({ -6000.0f, 0.0f, 5000.0f }); m_turtleshells.push_back(ts3);
    //m_backGround = NewGO<BackGround>(0, "background");

    if (m_ui) {
        m_ui->SetPlayer(m_player);
        m_ui->SetScorePointer(&Scoreboard);
    }


    m_goalPoint = NewGO<GoalPoint>(0, "goalPoint");

    g_soundEngine->ResistWaveFileBank(0, "Assets/sound/NormalStage.wav");

    //SoundSourceのオブジェクトを作成する。

    bgm = NewGO<SoundSource>(0);

    //WaveFileBankから登録されたwaveファイルのデータ（0番）を持ってくる。

    bgm->Init(0);

    //trueにすると、音がループする。

    bgm->Play(true);

    // SkyCube はメンバに保持
    m_skycube = NewGO<SkyCube>(0, "skycube");
    m_skycube->SetScale(Vector3::One * 10000.0f);
    m_skycube->SetType(enSkyCubeType_DayToon_3);
}

Game::~Game()
{
    // 主要オブジェクトは null ガード付きで削除
    if (m_player) { DeleteGO(m_player);      m_player = nullptr; }
    if (m_backGround) { DeleteGO(m_backGround);  m_backGround = nullptr; }
    if (m_gameCamera) { DeleteGO(m_gameCamera);  m_gameCamera = nullptr; }
    if (m_goalPoint) { DeleteGO(m_goalPoint);   m_goalPoint = nullptr; }
    if (m_ui) { DeleteGO(m_ui);          m_ui = nullptr; }
    if (m_skycube) { DeleteGO(m_skycube);     m_skycube = nullptr; }
    if (m_moveGround) { DeleteGO(m_moveGround); m_moveGround = nullptr; }
    if (bgm) { DeleteGO(bgm); bgm = nullptr; }
    
    for (auto* slime : m_slimes) DeleteGO(slime);
    m_slimes.clear();

    for (auto* ts : m_turtleshells) DeleteGO(ts);
    m_turtleshells.clear();

    for (auto* heart : m_lifeHearts) DeleteGO(heart);
    m_lifeHearts.clear();

    for (auto* rotationground : m_rotationgrounds) DeleteGO(rotationground);
    m_rotationgrounds.clear();
}

void Game::Update()
{

    
    // 時間更新
    m_timer += g_gameTime->GetFrameDeltaTime();

    int remainingTime = m_timeLimit - static_cast<int>(m_timer);
    if (remainingTime < 0) remainingTime = 0;

    // UI: 時間
    if (m_ui) {
        std::ostringstream oss;
        oss << std::setw(3) << std::setfill('0') << remainingTime;
        m_ui->SetTimeText(oss.str());
    }

    // スコア文字列生成（1回のみ）
    std::ostringstream scoreOss;
    scoreOss << std::setw(5) << std::setfill('0') << Scoreboard;
    std::string scoreText = scoreOss.str();

    // 敵処理
    for (Slime* slime : m_slimes) {
        if (slime && slime->IsDead() && !slime->IsScoreAdded()) {
            Scoreboard += 100;
            slime->MarkScoreAdded();
        }
        if (m_player && slime && m_player->GetAABB().Intersects(slime->GetAABB())) {

            // ヒットクールダウン
            m_player->ApplyDamage(1);
        }
    }
    for (TurtleShell* turtleshell : m_turtleshells) {
        if (turtleshell && turtleshell->IsDead() && !turtleshell->IsScoreAdded()) {
            Scoreboard += 100;
            turtleshell->MarkScoreAdded();
        }
        // プレイヤー当たり処理
    }

    // UI: スコア  
    if (m_ui) m_ui->SetScoreText(scoreText);

    // UI: ライフ
    if (m_player) {
        int life = m_player->GetLife();
        for (int i = 0; i < static_cast<int>(m_lifeHearts.size()); ++i) {
            m_lifeHearts[i]->SetVisible(i < life);
        }
        if (m_ui) {
            std::ostringstream lifeOss;
            lifeOss << life;
            //m_ui->SetLifeText(lifeOss.str());
        }
    }

    // プレイヤー死亡 → GameOver
    if (m_player && m_player->GetLife() <= 0) {
        NewGO<GameOver>(0, "gameOver");
        if (m_player) { DeleteGO(m_player); m_player = nullptr; }
        DeleteGO(this);
        return;
    }

    // ゴール到達判定
    float distance = 0.0f;
    if (m_player && m_goalPoint) {
        distance = (m_player->GetPosition() - m_goalPoint->GetPosition()).Length();
    }

    if (!m_isGameEnded && distance < 100.0f) {
        m_isGameEnded = true;

        NewGO<BossGround>(0, "bossground");

        // 旧シーン削除（nullptr 化徹底）
       /* for (auto* slime : m_slimes) DeleteGO(slime);
        m_slimes.clear();
        for (auto* ts : m_turtleshells) DeleteGO(ts);
        m_turtleshells.clear();
        for (auto* heart : m_lifeHearts) DeleteGO(heart);
        m_lifeHearts.clear();*/

        if (m_goalPoint) { DeleteGO(m_goalPoint);  m_goalPoint = nullptr; }
        if (m_ui) { DeleteGO(m_ui);         m_ui = nullptr; }
        if (m_gameCamera) { DeleteGO(m_gameCamera); m_gameCamera = nullptr; }
        if (m_backGround) { DeleteGO(m_backGround); m_backGround = nullptr; }
        if (m_player) { DeleteGO(m_player);     m_player = nullptr; }
        if (m_skycube) { DeleteGO(m_skycube);    m_skycube = nullptr; }

        DeleteGO(this); // 最後に Game 自身
        return;
    }

    // 時間切れ → GameOver
    if (remainingTime <= 0) {
        NewGO<GameOver>(0, "gameOver");
        if (m_player) { DeleteGO(m_player); m_player = nullptr; }
        DeleteGO(this);
        return;
    }
}

void Game::AddScore(int value)
{
    Scoreboard += value;
}

void Game::Render(RenderContext& rc)
{
      
    if (m_isGameEnded) return;                 // 終了フラグで即戻る
    m_fontRender.Draw(rc);   
    if (m_ui) m_ui->Render(rc);                // nullptr セーフ


}

