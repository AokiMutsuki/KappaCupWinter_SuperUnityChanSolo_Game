#pragma once

class Player;
class GameCamera :public IGameObject
{
public:
	GameCamera();
	~GameCamera();
	void Init();
	bool Start();
	void Update();
	void SetTarget(Player* player);
    bool IsValidVector(const Vector3& v)
	{
		return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
	}


	Player* m_player;
	Vector3 m_toCameraPos;
	Vector3 m_toCameraPosOld;
};

