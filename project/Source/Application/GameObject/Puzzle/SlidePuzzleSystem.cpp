#include "SlidePuzzleSystem.h"
#include"SoundManager/SoundManager.h"
#include<algorithm>
#include"CollisionManager.h"
#include"InputBind.h"
#include"TimeManager.h"
#include"FlagManager/FlagManager.h"
#include"VoiceSystem/VoiceSystem.h"
#include"Sound.h"
namespace {
    constexpr float openPuzzleBoxTime = 1.0f;
    constexpr float noActionTime = 60.0f;
    constexpr float skipButtonActiveTime = 80.0f;
}

Puzzle* SlidePuzzleSystem::currentPuzzle_ = nullptr;

SlidePuzzleSystem::SlidePuzzleSystem(const int horizontal, const int vertical, TextureFactory::Handle handle, const bool showResult)
{
    puzzle_ = std::make_unique<Puzzle>(horizontal, vertical, handle, showResult);
    puzzleObj_ = std::make_unique<PuzzleObj>();
    skip_ = std::make_unique<Skip>();
}

SlidePuzzleSystem::~SlidePuzzleSystem()
{
    puzzle_.reset();
    puzzleObj_.reset();
    currentPuzzle_ = nullptr;
}

void SlidePuzzleSystem::Initialize(const Vector3& pos, const float& rotY)
{
    FlagManager::SetFlag("SlidePuzzleIsActive", false);

    isActive_ = false;
    isEnd_ = false;
    isSkip_ = false;

    puzzle_->Init();
    puzzleObj_->Initialize(pos, rotY);

    openPuzzleBoxTimer_ = openPuzzleBoxTime;

    noActionTimer_ = noActionTime;

    skipActiveTimer_ = skipButtonActiveTime;

    skip_->Initialize();
    skip_->SetPos({ static_cast<float>(Window::GetClientWidth()) - 128.0f - 64.0f,  64.0f});
}

void SlidePuzzleSystem::InitStaticActiveFlag()
{
    FlagManager::SetFlag("SlidePuzzleIsActive", false);
}

void SlidePuzzleSystem::SetCurrentPtr()
{

    //最近のパズルを入れる
    currentPuzzle_ = puzzle_.get();
}

void SlidePuzzleSystem::Update(const Vector2& screenPos)
{
    //クリアしたら
    if (currentPuzzle_->IsClear() || isSkip_) {

        if (openPuzzleBoxTimer_ <= 0.0f) {
            if (!isEnd_) {
                SoundManager::PlayCorrectSE();
                //開ける
                puzzleObj_->SetIsOpen(true);
                //開けたとき一律でアクティブフラグを下げる
                FlagManager::SetFlag("SlidePuzzleIsActive", false);
                isActive_ = false;
                isEnd_ = true;
                VoiceSystem::Unload();
            }
        } else {
            openPuzzleBoxTimer_ -= TimeManager::DeltaTime();
        }

    }

    if (!FlagManager::HasFlag("SlidePuzzleIsActive")) {
        //一律でフラグがfalseな時はアクティブをfalseにする
        isActive_ = false;
    }

    if (isActive_) {
        noActionTimer_ -= TimeManager::DeltaTime();
        if (noActionTimer_ <= 0.0f) {
            VoiceSystem::LoadAndStart(VoiceSystem::HintTag::kPuzzle);
            noActionTimer_ = noActionTime;
        }

        skipActiveTimer_ -= TimeManager::DeltaTime();
        if (skipActiveTimer_ <= 0.0f) {
            //skipButtonを描画する
            if (!skip_->GetIsSkipDraw())
            {
                skip_->SetIsDraw(true);
                Sound::PlaySE(SoundFactory::BELL);
            }
            skipActiveTimer_ = 0.0f;
        }

        if (skip_->GetIsSkipDraw()) {
            if (skip_->IsHitSprite(screenPos)) {
                if (InputBind::IsClick()) {
                    isSkip_ = true;
                };
            }
        }

        currentPuzzle_->Game(screenPos);
    }

    puzzleObj_->Update();

#ifdef USE_IMGUI

    //デバッグ用に一旦
    if (Input::IsTriggerKey(DIK_P)) {
        isEnd_ = true;
    }

    ImGui::Begin("Game");
    ImGui::Checkbox("isEndPuzzle", &isEnd_);
    ImGui::SliderFloat("skipActiveTimer", &skipActiveTimer_,0.0f,skipButtonActiveTime);
    ImGui::SliderFloat("noActionTimer", &noActionTimer_,0.0f,noActionTime);
    ImGui::End();
#endif //USE_IMGUI

}

void SlidePuzzleSystem::Draw()
{
    puzzleObj_->Draw();
}

void SlidePuzzleSystem::DrawUI()
{

    if (isEnd_) {
        return;
    }

    if (isActive_) {
        currentPuzzle_->Draw();
        skip_->Draw();
    }
}

void SlidePuzzleSystem::RayCastHit(RaySprite& ray)
{

    if (isEnd_) {
        return;
    }

    //アクティブならヒットさせない
    if (isActive_) {
        return;
    }

    if (ray.Intersect(puzzleObj_.get())) {

        if (InputBind::IsClick()) {
            if (!isActive_) {
                isActive_ = true;
                //一律でスライドパズルをアクティブにする
                FlagManager::SetFlag("SlidePuzzleIsActive", true);
            }
        }
    }

}

void SlidePuzzleSystem::RegisterObj()
{
    puzzleObj_->RegisterObj();
}


