#include "GoldHeart.h"
#include"Lerp.h"
#include"DebugUI.h"
#include"../StageManager/StageManager.h"

void GoldHeart::Init()
{
    Item::Init();
    SetTranslate({0.0f,-1.2f,0.0f});
}

void GoldHeart::Update()
{

    if (IsUsed()) {
        UpdateAniTimer(2.0f);
        float localTimer = GetAniTimer() * 0.5f;
        const auto& [start, end] = GetStartEndPos();
        SetTranslate(Lerp(start, end, localTimer));
    }

    Item::Update();

}
