#include "IHeart.h"

void IHeart::Update()
{
    if (IsUsed()) {
        UpdateAniTimer(2.0f);
        float localTimer = GetAniTimer() * 0.5f;
        const auto& [start, end] = GetStartEndPos();
        SetTranslate(Lerp(start, end, localTimer));
    }

    Item::Update();
}
