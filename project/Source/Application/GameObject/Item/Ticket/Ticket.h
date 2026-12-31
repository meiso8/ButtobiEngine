#pragma once
#include "../Item.h"
#include"FlagManager/FlagManager.h"
class Ticket : public Item
{
public:
    Ticket() {
        SetObj("ticket.obj", "Ticket", "特別展古代エジプト入場券", "InformationStage",0.5f,Object3d::kLightModeHalfL,0.0f, 0.03125f * 0.75f,1.75f);
    }
     void Init();
    void Use() override { 

    }
    void Get()override {
        FlagManager::SetFlag("GetTicket");
    }
    void Update()override;
private:
    float generateAnimationTimer_ = 0.0f;
};

