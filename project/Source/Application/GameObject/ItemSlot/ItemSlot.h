#pragma once

#include<list>
#include<map>

#include"Sprite.h"
#include"Item/Item.h"

class ItemSlot {
public:
    /// @brief 最大スロット数の定数
    static const int kMaxSlots_ = 8;
public:
    ItemSlot();
    ~ItemSlot();
    void Init();
    void OnTriggerItemPickup(const std::shared_ptr<Item>& item);
    void Update();
    void ToScreen();
    bool AddItem(const std::shared_ptr<Item>& item);
    const bool CanUseItem(const std::shared_ptr<Item>& otherItem);
    void CombineItems(int indexA, int indexB);
    void DrawUI();
    void Draw();
    void ResetAndRemoveFromSlot(const std::shared_ptr<Item>& item);
    const std::array<std::shared_ptr<Item>, kMaxSlots_>& GetItemInSlot() {return  slots_; };
    const bool IsHoverSlot() { return isHoverSlot_; };
private:
    std::unique_ptr<Camera> itemCamera_ = nullptr;
    std::array<std::shared_ptr<Item>, kMaxSlots_> slots_;
    std::array<std::unique_ptr<Sprite>, kMaxSlots_> slotSprites_;
    std::unique_ptr<Sprite>handSprite_ = nullptr;
    std::unique_ptr<Sprite>frameSprite_ = nullptr;
    Matrix4x4 matViewport_;
    Matrix4x4 matInverseVPV_;

    float width_ = 0.0f;
    float height_ = 0.0f;
    int selectIndex_ = -1;
    bool isHoverSlot_ = false;
    const float kSpeed_ = 12.0f;
    Vector2 handSpritePos_ = {0.0f};
    bool hasSelectItem_ = false;
};
