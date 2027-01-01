#pragma once
#include "../IHeart/IHeart.h"

class HotHeart :public IHeart
{
public:
    HotHeart() {
        SetObj("heart.obj", "HotHeart", "500gの熱い心臓", "BalanceStage", 1.0f,Object3d::kLightModeHalfL,0.5f);
        //赤
        SetColor({ 1.0f,0.0f,0.0f,1.0f });
        SetMass(500);
    };
    void Init()override;

    void Use()override {
        //内部では基底クラスを呼ぶ
        IHeart::Use();
    }
    void Get()override {
        FlagManager::SetFlag("GetHotHeart");
        //内部では基底クラスを呼ぶ
        IHeart::Get();
    }
};

