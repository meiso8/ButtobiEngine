#pragma once
#include"HPGauge.h"
#include"HPIcon.h"
#include"PauseScreen.h"
#include"CurPos.h"
#include"ButtonSprite/ButtonSprite.h"

#include<unordered_map>

class EyeCatch;
class SlidePuzzleSystem;

class UIManager
{
    enum GageType {
        kEnemy,
        kPlayer,
    };

    enum class ThermoPhase {
        NO_THERMO,
        SHOW_THERMO_UI,
        FIRST_THERMO,
        THERMO_END,
    };
public:
    UIManager();
    ~UIManager();
    void Initialize();
    void UpdateGage();
    void UpdatePauseScreen();
    void DrawHPGauge();
    void DrawPauseScreen();
    void DrawCurPos();
    void DrawEffect();
    void CreateHpGage(const HPs& enemyHp, const HPs& playerHp);
    Vector2* GetCurPosPtr() {return curPos_->GetScreenPosPtr(); };
    void SetThermographyEndFlagPtr(const bool* flag) { isThermographyEndPtr_ = flag; };
private:
    void ThermoUpdate();
private:

    std::unique_ptr<PauseScreen> pauseScreen_;
    std::unordered_map<GageType, std::unique_ptr<HPGauge>>hpGauges_;
    std::unique_ptr<Sprite> effectSprite_ = nullptr;
    std::unique_ptr<CurPos>  curPos_ = nullptr;
    std::unique_ptr<ButtonSprite>  buttonSprite_ = nullptr;
    std::unique_ptr<EyeCatch>  eyeCatch_ = nullptr;

    //サーモグラフィースプライト
    std::unique_ptr<Sprite> thermoGraphySprite_ = nullptr;
   const bool* isThermographyEndPtr_ = nullptr;
   ThermoPhase thermoPhase_ = ThermoPhase::NO_THERMO;

};

