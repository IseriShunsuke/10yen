#pragma once
#include "KamataEngine.h"
#include "Coin.h"
#include"HitBox.h"
#include "Stage.h"
#include "Particle.h"
#include "IScene.h"


class GameScene : public IScene
{
public:
	~GameScene();

	void Initialize() override;

	void Update() override;

	void Draw() override;

	void AllCollision();

	SceneType GetNextScene() override;

	

	void Start();

	bool GetClear() { return isClear_; };
	bool GetOver() { return isOver_; };

	

private:
	//ステージ
	Stage stage_;
	KamataEngine::Model* stageModel_;

	//10円
	Coin coin_;
	KamataEngine::Model* yenModel_;
	KamataEngine::Vector3 yenRotation_;
	KamataEngine::Vector3 yenPosition_;
	//ゴール
	KamataEngine::WorldTransform goalTransform;
	KamataEngine::Model* goalModel_ = nullptr;

	//背景
	KamataEngine::WorldTransform haikeiTransform;
	KamataEngine::Model* haikeiModel_;

	//スタート演出
	uint32_t startBlackTexture;
	KamataEngine::Sprite* spriteStart3_;
	KamataEngine::Sprite* spriteStart2_;
	KamataEngine::Sprite* spriteStart1_;
	KamataEngine::Sprite* spriteStartGO_;
	float startTimer;

	// パーティクル
	Particle* particle_ = nullptr;
	std::list<Particle*> particles_;
	KamataEngine::Model* modelParticle_ = nullptr;

	void ParticleBorn(KamataEngine::Vector3 position);
	KamataEngine::Vector3 normalize(KamataEngine::Vector3 v);

	KamataEngine::Camera camera_;
	
	HitBox hitBox_;
	
	//ゲームオーバー演出用	
	uint32_t directiontexture;
	KamataEngine::Sprite* spriteDirection_;
	float directionTimer = 0.0f;

	bool hitGoal_;

	bool isClear_;
	bool isOver_;
	
	
};

