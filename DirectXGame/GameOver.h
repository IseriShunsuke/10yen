#pragma once
#include "KamataEngine.h"
#include "IScene.h"

class GameOver : public IScene
{
public:
	~GameOver()override;

	void Initialize()override;

	void Update()override;

	void Draw()override;

	SceneType GetNextScene() override;

	bool GetFinish() { return isFinish; }
private:
	KamataEngine::Sprite* spriteTitle_ = nullptr;

	uint32_t textureHandle_ = 0;

	bool isFinish = false;
};

