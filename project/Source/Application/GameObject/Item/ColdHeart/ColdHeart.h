#pragma once
#include "../IHeart/IHeart.h"

class ColdHeart :public IHeart
{
public:
    ColdHeart() {
        SetObj("heart.obj", "ColdHeart", "200gの冷たい心臓", "BalanceStage", 0.375f, Object3d::kLightModeHalfL, 0.5f, 0.03125f * 1.25f);
        //赤
        SetColor({ 1.0f,0.0f,0.0f,1.0f });
        SetMass(200);
    };
    void Init()override;

    void Use()override {
        SetScale({ size_,size_,size_ });
        SetRotate({ 1.0f,Math::kPi,0.0f });
    }
    void Get()override {
        FlagManager::SetFlag("GetColdHeart");
    }
private:
    const float size_ = 2.0f;

};

