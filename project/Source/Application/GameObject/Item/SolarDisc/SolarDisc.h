#pragma once
#include"../Item.h"
#include"FlagManager/FlagManager.h"

class SolarDisc : public Item {
public:
    SolarDisc() {
        //UseStageには何も入れない。
        SetObj("SolarDisc.obj", "SolarDisc", "見えないものが見えるようになる","",0.5f, Object3d::kLightModeLReflectance);
    }

   void Use() override {
   
   };
   void Get()override {
       FlagManager::SetFlag("GetSolarDisc");
   }
};
