#pragma once
#include"../Stage.h"
class DebugAnubisStage :public Stage
{
private:

public:
    DebugAnubisStage();
    ~DebugAnubisStage()override;
    void Initialize()override;
    void StageTransitionInitialize()override;
    void Update()override;
    void Draw()override;
    void CheckCollision(CollisionManager& collisionManager, RaySprite& raySprite)override;
    void DrawSprite()override;
};
