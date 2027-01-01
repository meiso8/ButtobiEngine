#include "ItemSlot.h"
#include"SoundManager/SoundManager.h"
#include"Input.h"
using namespace std;
#define rep(i,n)for(int i =0;i < n;++i)
#include"MakeMatrix.h"
#include<algorithm>
#include"InputBind.h"

ItemSlot::ItemSlot()
{
    width_ = static_cast<float>(Window::GetClientWidth());
    height_ = static_cast<float>(Window::GetClientHeight());

    //カメラについての
    itemCamera_ = std::make_unique<Camera>();
    itemCamera_->Initialize();


    itemCamera_->SetTransform(
        { .scale = { 1.0f,1.0f,1.0f },
        .rotate = { Math::ZERO },
        .translate = { 0.0f,0.0f,0.0f } }
    );

    matViewport_ = MakeViewportMatrix(0, 0, width_, height_, 0, 1);
    matInverseVPV_ = Inverse(itemCamera_->GetViewProjectionMatrix() * matViewport_);

    const float sizeX = 96.0f;

    rep(i, kMaxSlots_) {
        slotSprites_[i] = make_unique<Sprite>();
        slotSprites_[i]->Create(TextureFactory::SLOT, { 0.0f,0.0f });
        slotSprites_[i]->SetSize({ sizeX,sizeX });
        slotSprites_[i]->SetAnchorPoint({ 0.5f,0.5f });
        slotSprites_[i]->SetPosition({ (width_ - sizeX * kMaxSlots_ + sizeX) * 0.5f + i * sizeX,height_ - 64.0f });
    }

    handSpritePos_ = { width_ * 0.5f,height_ * 0.5f };

    handSprite_ = std::make_unique<Sprite>();
    handSprite_->Create(TextureFactory::HAND, handSpritePos_);
    handSprite_->SetAnchorPoint({ 0.5f,0.5f });

    frameSprite_ = std::make_unique<Sprite>();
    frameSprite_->Create(TextureFactory::PUZZLE_FRAME, slotSprites_[0]->GetPosition());
    frameSprite_->SetAnchorPoint({ 0.5f,0.5f });

    frameSprite_->SetSize({ sizeX + 8.0f,sizeX + 8.0f });
}

ItemSlot::~ItemSlot()
{

}


void ItemSlot::Init()
{
    for (auto& slot : slots_) {
        if (slot) {
            slot.reset();
        }
    }
    selectIndex_ = -1;
    isHoverSlot_ = false;
    handSpritePos_ = { width_ * 0.5f,height_ * 0.5f };
    handSprite_->SetPosition(handSpritePos_);

    frameSprite_->SetPosition(slotSprites_[0]->GetPosition());
}

void ItemSlot::OnTriggerItemPickup(const std::shared_ptr<Item>& item)
{
    if (AddItem(item)) {
        SoundManager::PlayCorrectSE();
    } else {
        SoundManager::PlayCancelSE();
    }
}

void ItemSlot::Update()
{
    Vector2 speed{};
    //コントローラー動いているとき
    if (Input::IsControllerStickPosMove(BUTTON_LEFT, 0, &speed)) {
        handSpritePos_.x += speed.x * kSpeed_;
        handSpritePos_.y -= speed.y * kSpeed_;

    } else if (Input::IsMouseMove()) {
        //マウスを動かしているとき
        handSpritePos_ = Input::GetCursorPosition();
    }

    handSpritePos_.x = std::clamp(handSpritePos_.x, 0.0f, width_);
    handSpritePos_.y = std::clamp(handSpritePos_.y, 0.0f, height_);

    handSprite_->SetPosition(handSpritePos_);

    isHoverSlot_ = false;

    for (int i = 0; i < kMaxSlots_; ++i) {
        auto& sprite = slotSprites_[i];
        if (sprite) {
            if (IsCollision(handSpritePos_, *sprite)) {
                if (slots_[i]) {

                    isHoverSlot_ = true;

                    if (InputBind::IsClick()) {
                        //スロットの中にアイテムがあればUseIndexを設定する。
                        selectIndex_ = i;
                    }

                }
            }
        }
    }

    hasSelectItem_ = false;

    if (selectIndex_ < kMaxSlots_ && selectIndex_ >= 0 && slots_[selectIndex_] && slotSprites_[selectIndex_]) {
        hasSelectItem_ = true;
        frameSprite_->SetPosition(slotSprites_[selectIndex_]->GetPosition());
    }

}

void ItemSlot::ToScreen()
{
    itemCamera_->UpdateMatrix(); // カメラ行列を更新
    matViewport_ = MakeViewportMatrix(0, 0, width_, height_, 0, 1);
    matInverseVPV_ = Inverse(itemCamera_->GetViewProjectionMatrix() * matViewport_);

    for (int i = 0; i < slotSprites_.size(); ++i) {
        if (!slots_[i]) continue;

        if (slots_[i]->IsGet() && slots_[i]->IsGetAnimEnd() || slots_[i]->IsUsed()) {
            //すでに使われていたら入れない
            continue;
        };

        // スプライトのスクリーン座標を取得（2D）
        Vector2 screenPos = slotSprites_[i]->GetPosition();
        slots_[i]->UpdateGetAnimation(screenPos, matInverseVPV_);

        if (slots_[i]->IsGetAnimEnd()) {
            slots_[i]->Get();
            selectIndex_ = i;
        }
    }

}

bool ItemSlot::AddItem(const std::shared_ptr<Item>& item)
{
    //すでに使われていたら入れない
    if (item->IsUsed() || item->IsGet()) {
        return false;
    }

    for (int i = 0; i < slotSprites_.size(); ++i) {

        auto& slot = slots_[i];
        if (slot) { continue; };

        slot = item;
        slot->Init();
        //ゲットするための設定
        slot->SettingForGetAnimation();

        return true;

    }
    return false; // 空きスロットがなかった
}

const bool ItemSlot::CanUseItem(const std::shared_ptr<Item>& otherItem)
{
    if (!otherItem) {
        //アイテムがなかったため
        SoundManager::PlayCancelSE();
        return false;
    }

    if (selectIndex_ < 0 || selectIndex_ >= kMaxSlots_) {
        //範囲外のため　
        SoundManager::PlayCancelSE();
        return false;
    }

    auto& item = slots_[selectIndex_];

    if (item && !item->IsUsed() && item->IsGet()) {

        if (otherItem == item) {
            SoundManager::PlayCorrectSE();
            item->BaseUse();
            item->Use();
            item.reset();
            selectIndex_ = -1;
            return true;
        }
    }


    // 使用していた、または持っていないまたはアイテムがなかった。または使用するべき物を選択していない。
    SoundManager::PlayCancelSE();
    return false;
}

void ItemSlot::CombineItems(int indexA, int indexB)
{
    if (!slots_[indexA] || !slots_[indexB]) return;
    auto combined = slots_[indexA]->CombineWith(slots_[indexB]);

    if (!combined) { combined = slots_[indexB]->CombineWith(slots_[indexA]); }

    if (combined) {
        slots_[indexA] = combined;
        selectIndex_ = indexA;
        slots_[indexB].reset();
        SoundManager::PlayCorrectSE();
    } else {
        SoundManager::PlayCancelSE();
    }
}

void ItemSlot::DrawUI()
{
    for (auto& sprite : slotSprites_) {
        if (sprite) {
            sprite->Draw();
        }
    }

    if (hasSelectItem_) {
        frameSprite_->Draw();
    }

    if (isHoverSlot_) {
        handSprite_->Draw();
    }


}

void ItemSlot::Draw()
{
    for (auto& item : slots_) {
        if (item && item->IsGet() && !item->IsUsed()) {
            item->Draw(true, *itemCamera_);
        }
    }

}

void ItemSlot::ResetAndRemoveFromSlot(const std::shared_ptr<Item>& item)
{

    if (!item) {
        return;
    }

    item->Init();

    for (auto& slotItem : slots_) {
        if (slotItem== item) {
            slotItem.reset();
            selectIndex_ = -1;
            break;
        }
    }

}


