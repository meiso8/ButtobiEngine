#include "BalanceStage.h"
#include"TimeManager.h"
#include"DebugUI.h"
namespace {
    constexpr float kMeltTime = 20.0f;
}

BalanceStage::BalanceStage()
{
}

void BalanceStage::Initialize()
{
    meltTime_ = 0.0f;
    isMelt_ = false;
}

void BalanceStage::StageTransitionInitialize()
{
    //ステージのロード
    LoadAndCreateObject("BalanceStage_objectEditor");

    GetMemoManager()->GenerateMemos({});

    GetPlayer()->Init({ 0.0f, 0.0f, 0.0f });

    GetItemManager()->GenerateItems({});

}

void BalanceStage::Update()
{

#ifdef _DEVELOP

    if (ImGui::Begin("Game")) {
        ImGui::Checkbox("isMelt", &isMelt_);
        ImGui::End();
    }
#endif

    //溶けちゃうよ～
    if (isMelt_) {

        meltTime_ += TimeManager::DeltaTime();
        meltTime_ = std::min(meltTime_, kMeltTime);

        for (auto& obj : GetObjectSet()) {
            //アヌビス神の像が溶けちゃう！
            if (obj->obj_->GetObjectName() == "Anubis") {
                obj->obj_->SetMeltDataTime(meltTime_);
            }
        }
    }

}

void BalanceStage::Draw()
{
}

void BalanceStage::DrawSprite()
{
}

void BalanceStage::CheckCollision(CollisionManager& collisionManager, RaySprite& raySprite)
{
}
