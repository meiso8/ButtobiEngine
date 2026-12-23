#include "UIManager.h"
#include"Window.h"
#include"ItemManager/ItemManager.h"
#include"Input.h"
#include"EyeCatch/EyeCatch.h"
#include"FlagManager/FlagManager.h"
#include"InputBind.h"
#include"Sound.h"

UIManager::UIManager()
{

    const float height = static_cast<float>(Window::GetClientHeight());
    const float width = static_cast<float>(Window::GetClientWidth());

    effectSprite_ = std::make_unique<Sprite>();
    effectSprite_->Create(TextureFactory::WHITE_1X1, { 0.0f,0.0f }, { 1.0f,0.75f,0.75f,1.0f });
    effectSprite_->SetSize({ width,height });

    thermoGraphySprite_ = std::make_unique<Sprite>();
    thermoGraphySprite_->Create(TextureFactory::UI_THERMOGRAPHY, { width * 0.5f,height * 0.5f });
    thermoGraphySprite_->SetAnchorPoint({ 0.5f,0.5f });

    buttonSprite_ = std::make_unique<ButtonSprite>();

    curPos_ = std::make_unique<CurPos>();
    curPos_->Initialize();

    pauseScreen_ = std::make_unique<PauseScreen>();
    pauseScreen_->SetCurPosPtr(curPos_->GetScreenPosPtr());

    eyeCatch_ = std::make_unique<EyeCatch>();

}

UIManager::~UIManager()
{
    hpGauges_.clear();

}

void UIManager::Initialize()
{
    for (const auto& [type, gauge] : hpGauges_) {
        gauge->Initialize();
    }

    buttonSprite_->Initialize();
    pauseScreen_->Initialize();
    curPos_->Initialize();
    eyeCatch_->Initialize();

    thermoPhase_ = ThermoPhase::NO_THERMO;

}

void UIManager::UpdateGage()
{
    for (const auto& [type, gauge] : hpGauges_) {
        gauge->Update();
    }


}

void UIManager::UpdatePauseScreen()
{

    buttonSprite_->Update();

    if (pauseScreen_->GetIsActive()) {
        //ポーズスクリーンがアクティブなら
        curPos_->Update();
    } else {
        curPos_->Initialize();
#ifdef _RELEASE
        if (!Input::IsPressKey(DIK_ESCAPE)) {
            Input::SetCursorPosition(*curPos_->GetScreenPosPtr());
        }
#endif // _RELEASE
    }

    pauseScreen_->Update();

    ThermoUpdate();

}

void UIManager::DrawHPGauge()
{
    for (const auto& [type, gauge] : hpGauges_) {
        gauge->Draw();
    }

}

void UIManager::DrawPauseScreen()
{
    pauseScreen_->Draw();
}

void UIManager::DrawCurPos()
{
    Sprite::PreDraw();

    if (thermoPhase_ == ThermoPhase::SHOW_THERMO_UI) {
        thermoGraphySprite_->Draw();
    }
    buttonSprite_->Draw();

    

    if (thermoPhase_ >= ThermoPhase::FIRST_THERMO && thermoPhase_ < ThermoPhase::THERMO_END) {
        //最初にサーモグラフィーが行われている状態でサーモグラフィーがエンドまで届いていないときに描画する
        eyeCatch_->Draw();
    }

    if (pauseScreen_->GetIsActive()) {
        curPos_->Draw();
    }

}

void UIManager::DrawEffect()
{
    Sprite::PreDraw(kBlendModeMultiply);
    effectSprite_->Draw();
}

void UIManager::CreateHpGage(const HPs& enemyHp, const HPs& playerHp)
{
    hpGauges_.emplace(GageType::kEnemy, std::make_unique<HPGauge>());
    hpGauges_[kEnemy]->SetHpPtr(&enemyHp);
    hpGauges_[kEnemy]->Setting({ 640.0f,16.0f }, { 640.0f,32.0f }, { 0.5f,0.0f });

    hpGauges_.emplace(GageType::kPlayer, std::make_unique<HPGauge>());
    hpGauges_[kPlayer]->SetHpPtr(&playerHp);
    hpGauges_[kPlayer]->Setting({ 640.0f,16.0f }, { 640.0f,static_cast<float>(Window::GetClientHeight()) - 136.0f }, { 0.5f,0.0f });

}

void UIManager::ThermoUpdate()
{



    if (thermoPhase_ == ThermoPhase::THERMO_END) {
        return;
    }

    if (thermoPhase_ == ThermoPhase::NO_THERMO) {
        if (FlagManager::HasFlag("GetSolarDisc")) {
            thermoPhase_ = ThermoPhase::SHOW_THERMO_UI;
        }
    } else if (thermoPhase_ == ThermoPhase::SHOW_THERMO_UI) {

        thermoGraphySprite_->Update();

        if (InputBind::InputBind::IsClickR()) {
            thermoPhase_ = ThermoPhase::FIRST_THERMO;
        }
    } else if (thermoPhase_ == ThermoPhase::FIRST_THERMO) {

        //最初にサーモグラフィーが行われている状態でサーモグラフィーがエンドまで届いていないときに
        eyeCatch_->Update();


        if (InputBind::IsClickReleaseR()) {
            //もし途中で離したら　フェーズを戻す
            thermoPhase_ = ThermoPhase::SHOW_THERMO_UI;
            eyeCatch_->Initialize();
        }

        //もし終了を検知したら
        if (isThermographyEndPtr_ && *isThermographyEndPtr_) {
            //サーモ成功
            thermoPhase_ = ThermoPhase::THERMO_END;
        }
    }
}


