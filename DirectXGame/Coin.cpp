#include "Coin.h"

using namespace KamataEngine;

Coin::~Coin()
{
}

void Coin::Initialize(Model* model, Camera* camera, const Vector3& position)
{

	worldTransform_.Initialize();
	worldTransform_.translation_ = position;
	worldTransform_.scale_ = { 1.0f,1.0f,1.0f };
	worldTransform_.rotation_ = { 0.0f,0.0f,0.0f };

	//ステージ

	camera_ = camera;

	model_ = model;

	gravity_ = 0.4f;

	isHit = false;
	isHit2 = false;
	isHit3 = false;
	isHit4 = false;
	isHit5 = false;

	isFinish = false;
	isClear = false;

	isPhysicalReflection_ = false;
	reflectionPower = 0.0f;
	restitution = 0.1f;

	previousInput = false;
	nowInput = false;

}

void Coin::Update()
{
	if (isHit || isHit2 || isHit3 || isHit4 || isHit5)
	{
		hitStage_ = true;
	}
	else
	{
		hitStage_ = false;
	}


	if (!isHit && !isHit2 && !isHit3 && !isHit4 && !isHit5)
	{
		if (!isClear)
		{
				GravityFall();
		}
	}


	if (worldTransform_.translation_.x <= -20.0f)
	{
		worldTransform_.translation_.x = -20.0f;
		hitWall_ = true;

		

		if (!hitStage_)
		{
			isPhysicalReflection_ = true;
			reflectionPower = shotPower_;
			reflectionPower = -reflectionPower * restitution;
		}
	}
	else if (worldTransform_.translation_.x > 10.0f)
	{
		worldTransform_.translation_.x = 10.0f;
		hitWall_ = true;

		if (!hitStage_)
		{
			isPhysicalReflection_ = true;
			reflectionPower = shotPower_;
			reflectionPower = -reflectionPower * restitution;
		}
	}
	else
	{
		hitWall_ = false;
		
	}

	if (hitStage_ && hitWall_)
	{
		isPhysicalReflection_ = false;
	}

	if (hitPower_ == 0)
	{
		shot_ = false;
	}


	worldTransform_.UpdateMatrix();
}

void Coin::MoveCoin()
{
	if (!isClear)
	{

		



		if (Input::GetInstance()->PushKey(DIK_A)) {
			previousInput = previousInput;
			nowInput = true;

			hitPower_ -= 0.01f;
			if (hitPower_ <= -1.0f)
			{
				hitPower_ = -1.0f;
			}

		}
		else if (Input::GetInstance()->PushKey(DIK_D)) {
			previousInput = previousInput;
			nowInput = true;

			hitPower_ += 0.01f;
			if (hitPower_ >= 1.0f)
			{
				hitPower_ = 1.0f;
			}
			previousInput = true;
		}
		else if (previousInput && !nowInput)
		{
			shotPower_ = hitPower_;
			
				shot_ = true;
		}
		else
		{
			previousInput = previousInput;
			nowInput = false;
			

		}

		if (shot_)
		{
			if (isPhysicalReflection_)
			{
				shotPower_ = reflectionPower;
			}

			worldTransform_.translation_.x += shotPower_ * 1.0f;
			if (shotPower_ > 0.0f)
			{
				shotPower_ -= 0.1f;
				if (shotPower_ <= 0)
				{
					hitPower_ = 0.0f;
					shot_ = false;
				}
			}
			if (shotPower_ < 0.0f)
			{
				shotPower_ += 0.1f;
				if (shotPower_ >= 0)
				{
					hitPower_ = 0.0f;
					shot_ = false;
				}
			}

			if (shotPower_ == 0)
			{
				hitPower_ = 0.0f;
				shot_ = false;
			}


			if (hitStage_)
			{
				worldTransform_.translation_.y += 1.0f;
			}



			gravity_ = 0.1f;
		}

	}
	else
	{
		worldTransform_.translation_.x = 6.0f;
		worldTransform_.translation_.y = -44.0f;

		worldTransform_.translation_.z += 0.01f;
		worldTransform_.rotation_.y += 0.1f;

		if (worldTransform_.translation_.z > 2.0f)
		{
			isFinish = true;
		}
	}

}

void Coin::HitStage(float angle)
{
	float speed = 0.1f;

	// ステージの接線方向
	Vector2 dir = {
		std::cos(angle),
		std::sin(angle)
	};

	worldTransform_.translation_.x -= dir.x * speed;
	if (!hitWall_)
	{
		worldTransform_.translation_.y -= dir.y * speed;
	}

	// // ステージの接線方向
	//Vector2 tangent = {
	//	std::cos(angle),
	//	std::sin(angle)
	//};

	//// ステージの法線方向
	//Vector2 normal = {
	//	-std::sin(angle),
	//	 std::cos(angle)
	//};

	//// 滑る速度
	//float slideSpeed = 0.1f;

	//// 接線方向に移動
	//worldTransform_.translation_.x -= tangent.x * slideSpeed;
	//if (!hitStage_)
	//{
	//	worldTransform_.translation_.y -= tangent.y * slideSpeed;
	//}
}

void Coin::GravityFall()
{
	worldTransform_.translation_.y -= gravity_;//重力落下
}

void Coin::Collision(WorldTransform* stage1, WorldTransform* stage2, WorldTransform* stage3, WorldTransform* stage4, WorldTransform* stage5)
{


	isHit = hitBox_.IsCollisionStage(worldTransform_, *stage1);

	isHit2 = hitBox_.IsCollisionStage(worldTransform_, *stage2);

	isHit3 = hitBox_.IsCollisionStage(worldTransform_, *stage3);

	isHit4 = hitBox_.IsCollisionStage(worldTransform_, *stage4);

	isHit5 = hitBox_.IsCollisionStage(worldTransform_, *stage5);


	
	if (isHit)
	{
		
		HitStage(stage1->rotation_.z);						//									//
	}														//									//
	else if (isHit2)										//									//
	{														//									//
		HitStage(stage2->rotation_.z);						//									//
	}														//									//
	else if (isHit3)										//									//
	{														//				計算はcoin.cpp		//
															//					HitStageで		//
		HitStage(stage3->rotation_.z);						//									//
	}														//									//
	else if (hitWall_)										//									//
	{														//									//
															//									//
		HitStage(stage4->rotation_.z);						//									//
	}														//									//
	else if (isHit5)										//									//
	{														//									//
															//									//
															//									//
		HitStage(stage5->rotation_.z);						//									//

	}
}

void Coin::PowerAndGravity()
{
	if (hitWall_)
	{
		if (isHit)
		{
			gravity_ = 0.0f;

		}
		if (isHit2)
		{
			shotPower_ = 0.0f;
		}
		if (isHit3)
		{
			gravity_ = 0.0f;

		}
		if (isHit4)
		{
			shotPower_ = 0.0f;
		}
		if (isHit5)
		{
			gravity_ = 0.0f;
			shotPower_ = 0.0f;

		}


	}
}

void Coin::Draw()
{
	model_->Draw(worldTransform_, *camera_);
}
