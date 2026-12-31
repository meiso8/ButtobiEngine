#pragma once
#include "../Item.h"
#include"FlagManager/FlagManager.h"

class Scarab :
    public Item
{
public:
    Scarab() {
        SetObj("scarab.obj", "Scarab", "フンコロガシのスカラベ","MeltStage");
    }
    void Use() override {

    }   
    void Get()override {
        FlagManager::SetFlag("GetGlass");
    }
};

