#pragma once
#include"../Item.h"
#include"FlagManager/FlagManager.h"

class Glass : public Item {
public:
    void Init()override;
    Glass() {
        SetObj("glass.obj","Glass", "古代エジプト文明のガラスの壺", "MeltStage", 0.2f, Object3d::kLightModeLReflectance,0.0f, 0.03125f * 0.75f);
        SetGlass(0.667f,1.0f);
    }
    void Update()override;
    void Use() override {
        //トランスフォーム
        SetRotate(Math::ZERO);
    };
    void Get()override {
        FlagManager::SetFlag("GetGlass");
    }
}; 
