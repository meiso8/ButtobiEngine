#pragma once
#include"../Item.h"
#include"FlagManager/FlagManager.h"

class SunMedal : public Item {
public:
    SunMedal() {
        SetObj("sunMedal.obj", "SunMedal", "神聖な力を秘めたメダル。","");
    }
    void Use() override {
    }
    void Get()override {
        FlagManager::SetFlag("GetSunMedal");
    }
};
