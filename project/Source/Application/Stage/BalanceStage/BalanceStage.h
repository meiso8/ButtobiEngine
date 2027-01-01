#pragma once
#include"../Stage.h"
class Balance;
class Feather;
class BalanceStage :public Stage
{
private:
    /// @brief 溶け時間
    float meltTime_ = 0.0f;
    /// @brief 溶けるかどうか
    bool isMelt_ = false;

    /// @brief 天秤
    std::unique_ptr<Balance>balance_ = nullptr;
    /// @brief マアトの羽
    std::unique_ptr<Feather>feather_ = nullptr;
public:

    BalanceStage();
    void Initialize()override;
    void StageTransitionInitialize()override;
    void Update()override;
    void Draw()override;
    void DrawSprite()override;
    void CheckCollision(CollisionManager& collisionManager, RaySprite& raySprite)override;
};
