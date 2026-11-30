#pragma once
#include "KamataEngine.h"
#include "MyMath.h"

// 左右に往復移動する足場（床）
class MovingFloor {

public:
	void Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, const KamataEngine::Vector3& position);

	void Update();

	void Draw();

	AABB GetAABB();

	KamataEngine::Vector3 GetWorldPosition();

	// 直前のフレームからのX方向の移動量（プレイヤーを一緒に運ぶために使用）
	float GetDeltaX() const { return deltaX_; }

private:
	KamataEngine::WorldTransform worldTransform_;

	KamataEngine::Model* model_ = nullptr;

	KamataEngine::Camera* camera_ = nullptr;

	KamataEngine::Vector3 basePosition_ = {}; // 左右移動の中心座標

	float moveTimer_ = 0.0f;

	float deltaX_ = 0.0f;

	static inline const float kWidth = 1.0f;
	static inline const float kHeight = 1.0f;

	static inline const float kMoveAmplitude = 7.0f; // 左右移動の振れ幅
	static inline const float kMoveSpeed = 0.5f;      // 左右移動の速さ
};
