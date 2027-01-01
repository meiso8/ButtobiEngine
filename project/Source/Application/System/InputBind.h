#pragma once
#include"Input.h"

class InputBind
{
public:
    static bool IsClick();

    static bool IsPressMoveL(const bool useXbox = true);
    static bool IsPressMoveR(const bool useXbox = true);
    static bool IsPressMoveF(const bool useXbox = true);
    static bool IsPressMoveB(const bool useXbox = true);

    static bool IsTriggerMoveL();
    static bool IsTriggerMoveR();
    static bool IsTriggerMoveF();
    static bool IsTriggerMoveB();

    static bool IsPressSpeedButton();
    static bool IsTriggerJump();
    static bool IsClickR();
    static bool IsClickReleaseR();
    static bool IsClickPressR();
    static bool IsTriggerMenuKey();

};

