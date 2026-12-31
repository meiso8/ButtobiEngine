#pragma once
#include"../Item.h"
#include"FlagManager/FlagManager.h"

class SunRod : public Item {
public:
    SunRod() {
        SetObj("sunMedal.obj","SunRod", "太陽の力を宿した神聖な杖。","");
    }
    void Use() override {
 
    }
    void Get()override {
        FlagManager::SetFlag("GetSunRod");
    }
};
