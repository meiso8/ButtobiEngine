#pragma once
#include"../Item.h"
#include"FlagManager/FlagManager.h"
class IHeart : public Item {
public:
    IHeart() {
        SetObj("heart.obj", "IHeart", "心臓", "BalanceStage");
        //赤
        SetColor({ 1.0f,0.0f,0.0f,1.0f });
    };

    void Use()override {

    }
    void Get()override {
   
    }
    /// @brief 質量を得る
    /// @return 質量
    const int GetMass() { return mass_; };
    void Update()override;
protected:
    /// @brief 質量を設定する
    /// @param mass  質量
    void SetMass(const int mass) { mass_ = mass; }
private:

    int mass_ = 100;
};

