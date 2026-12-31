#pragma once
#include"../Item.h"

class IHeart : public Item {

  void Init()override;
  IHeart() {
    SetObj("heart.obj", "Heart", "心臓", "");
  }
   void Update()override;
   void Use() override;
};

