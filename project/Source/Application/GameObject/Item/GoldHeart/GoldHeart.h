#pragma once
#include"../Item.h"
#include"FlagManager/FlagManager.h"
class GoldHeart : public Item {
public:
     void Init()override;
    GoldHeart() {
        SetObj("heart.obj", "GoldHeart", "何かにはめ込むことで力を発揮する。", "MummyStage", 1.0f, Object3d::kLightModeLReflectance, 1.0f);
    }
    void Update()override;
    void Use() override {
        SetRotate(useRotate_);
    };
    void Get()override {
        FlagManager::SetFlag("GetGoldHeart");
    }
private:
    // 使用したときの回転
    const Vector3 useRotate_ = { 4.7f,1.57f,0.0f };
};
