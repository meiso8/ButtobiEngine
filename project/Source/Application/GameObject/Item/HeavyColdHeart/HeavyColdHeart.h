#pragma once
#include "../IHeart/IHeart.h"

class HeavyColdHeart :public IHeart
{
public:
    HeavyColdHeart(){
        SetObj("heart.obj", "HeavyColdHeart", "300gの冷たい心臓", "BalanceStage", 0.375f, Object3d::kLightModeHalfL, 0.5f, 0.03125f * 2.0f);
        //赤
        SetColor({ 1.0f,0.1f,0.1f,1.0f });
        SetMass(300);
    };
    void Init()override;
    void Use()override { 
        SetScale({ size_,size_,size_ });
        SetRotate({ 0.5f,Math::kPi,0.0f });
    }
    void Get()override {
        FlagManager::SetFlag("GetHeavyColdHeart");
    }
private:
    const float size_ = 3.0f;
    
};

