#include "Glass.h"
#include"TimeManager.h"

namespace {
    constexpr Vector3 kInitPos = { 8.5f,1.111f,-5.0f };
}

void Glass::Init()
{
    Item::Init();
    SetTranslate(kInitPos);
    SetMeltData(0.5f,0.4f, 0.0f, 0.0f);
}

void Glass::Update()
{

    if (IsUsed()) {
        //溶ける
        UpdateMelt(20.0f);
        //アニメーションタイマー　
        UpdateAniTimer(2.0f);
        float localTimer = GetAniTimer() * 0.5f;
        const auto& [start, end] = GetStartEndPos();
        SetTranslate(Lerp(start, end, localTimer));
    }

    Item::Update();

}

