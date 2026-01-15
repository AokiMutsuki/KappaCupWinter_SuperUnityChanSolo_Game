#pragma once
class Game;
class Player;

class Fireball : public IGameObject
{
public:
    Fireball();
    ~Fireball();

    bool Start() override;
    void Update() override;
    void Render(RenderContext& rc) override;

    void SetPosition(const Vector3& pos) { m_position = pos; }
    void SetVelocity(const Vector3& vel) { m_velocity = vel; }

private:
    ModelRender m_modelRender;
    Vector3 m_position;
    Vector3 m_velocity;
    float m_lifeTime = 1.0f; // 1秒で消える
    CollisionObject m_collision;
    SoundSource* m_bgm;
    



};

