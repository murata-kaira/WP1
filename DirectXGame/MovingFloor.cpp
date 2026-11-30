#include "MovingFloor.h"
#include <cmath>

using namespace KamataEngine;
using namespace MathUtility;

void MovingFloor::Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, const KamataEngine::Vector3& position) {

	assert(model);

	model_ = model;

	camera_ = camera;

	worldTransform_.Initialize();

	worldTransform_.translation_ = position;

	basePosition_ = position;

	moveTimer_ = 0.0f;

	deltaX_ = 0.0f;
}

void MovingFloor::Update() {

	moveTimer_ += 1.0f / 60.0f;

	float previousX = worldTransform_.translation_.x;

	// 左右に往復移動する足場
	worldTransform_.translation_.x = basePosition_.x + std::sin(moveTimer_ * kMoveSpeed) * kMoveAmplitude;

	deltaX_ = worldTransform_.translation_.x - previousX;

	worldTransform_.matWorld_ = MakeAffineMatrix(worldTransform_.scale_, worldTransform_.rotation_, worldTransform_.translation_);

	worldTransform_.TransferMatrix();
}

void MovingFloor::Draw() { model_->Draw(worldTransform_, *camera_); }

Vector3 MovingFloor::GetWorldPosition() {

	Vector3 worldPos;
	worldPos.x = worldTransform_.matWorld_.m[3][0];
	worldPos.y = worldTransform_.matWorld_.m[3][1];
	worldPos.z = worldTransform_.matWorld_.m[3][2];

	return worldPos;
}

AABB MovingFloor::GetAABB() {

	Vector3 worldPos = GetWorldPosition();
	AABB aabb;

	aabb.min = {worldPos.x - kWidth / 2.0f, worldPos.y - kHeight / 2.0f, worldPos.z - kWidth / 2.0f};
	aabb.max = {worldPos.x + kWidth / 2.0f, worldPos.y + kHeight / 2.0f, worldPos.z + kWidth / 2.0f};

	return aabb;
}
