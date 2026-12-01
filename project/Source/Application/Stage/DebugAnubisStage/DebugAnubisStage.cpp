#include "DebugAnubisStage.h"

DebugAnubisStage::DebugAnubisStage()
{
}

DebugAnubisStage::~DebugAnubisStage()
{
}

void DebugAnubisStage::Initialize()
{
}

void DebugAnubisStage::StageTransitionInitialize()
{

    //ステージのロード
    LoadAndCreateObject("DebugAnubis_objectEditor");


  
    GetPlayer()->Init({ 3.25f, 0.0f, -3.25f });

    GetItemManager()->GenerateItems({});
}

void DebugAnubisStage::Update()
{
}

void DebugAnubisStage::Draw()
{
}

void DebugAnubisStage::CheckCollision(CollisionManager& collisionManager, RaySprite& raySprite)
{
}

void DebugAnubisStage::DrawSprite()
{
}
