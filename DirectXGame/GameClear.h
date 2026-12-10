#pragma once
#include "KamataEngine.h"
#include "IScene.h"

class GameClear : public IScene
{
public:
	~GameClear()override;

	void Initialize()override;

	void Update()override;

	void Draw()override;

	SceneType GetNextScene() override;

	bool GetFinish() { return isFinish; }
private:

	KamataEngine::Model* model_;
	KamataEngine::WorldTransform worldTransform_;

	KamataEngine::Model* modelHaikei_;
	KamataEngine::WorldTransform haikeiWorldTransform_;

	KamataEngine::Sprite* spriteUI_ = nullptr;

	uint32_t UItexture_;

	KamataEngine::Camera camera_;

	bool isFinish = false; 
};

