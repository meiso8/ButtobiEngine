#include "ItemManager.h"
#include"AABB.h"
#include"Line.h"
#include"Vector3.h"
#include "CollisionManager.h"
#include"InputBind.h"
#include"DebugUI.h"
#include"RaySprite/RaySprite.h"
#include"SoundManager/SoundManager.h"

#include "../Item/SunMedal/SunMedal.h"
#include "../Item/GoldHeart/GoldHeart.h"
#include"../Item/SunRod/SunRod.h"
#include"../Item/SolarDisc/SolarDisc.h"
#include"../Item/Glass/Glass.h"
#include"../Item/Scarab/Scarab.h"
#include"../Item/Ticket/Ticket.h"
#include"../Item/ColdHeart/ColdHeart.h"
#include"../Item/HeavyColdHeart/HeavyColdHeart.h"
#include"../Item/HotHeart/HotHeart.h"

#include"Line.h"
#include"FlagManager/FlagManager.h"
#include"ObjectManager/ObjectManager.h"
#include"Object3d.h"
#include"../ItemSlot/ItemSlot.h"


ItemManager::~ItemManager()
{
    items_.clear();
}

ItemManager::ItemManager()
{

}

void ItemManager::GenerateItems(const std::vector<std::string>& itemNames)
{
    //  前のステージの「未取得」のアイテムだけを削除（所持品は残す）
    for (auto it = items_.begin(); it != items_.end(); ) {
        if (!it->second->IsGet() && !it->second->IsUsed()) {
            it = items_.erase(it); // 未取得且未使用なら削除してイテレータを進める
        } else {
            ++it;
        }
    }

    for (const auto& name : itemNames) {

        // すでに存在しているなら生成をスキップ
        if (items_.find(name) != items_.end()) {
            continue;
        }

        std::shared_ptr<Item> item = nullptr;


        if (name == "Ticket") {
            item = std::make_shared<Ticket>();
        } else if (name == "SunMedal") {
            item = std::make_shared<SunMedal>();
        } else if (name == "GoldHeart") {
            item = std::make_shared<GoldHeart>();
        } else if (name == "SunRod") {
            item = std::make_shared<SunRod>();
        } else if (name == "SolarDisc") {
            item = std::make_shared<SolarDisc>();
        } else if (name == "Glass") {
            item = std::make_shared<Glass>();
        } else if (name == "Scarab") {
            item = std::make_shared<Scarab>();
        } else if (name == "ColdHeart") {
            item = std::make_shared<ColdHeart>();
        } else if (name == "HeavyColdHeart") {
            item = std::make_shared<HeavyColdHeart>();
        } else if (name == "HotHeart") {
            item = std::make_shared<HotHeart>();
        }

        if (item) {
            item->Init();
            items_[name] = item;
        }
    }
}

void ItemManager::Init() {

    for (auto& [name, item] : items_) {
        item->Init();
    }

    items_.clear(); // 既存のアイテムをクリア

}

void ItemManager::Update() {

    for (auto& [name, item] : items_) {
        item->Update();
    }
}

void ItemManager::Draw(Camera& camera) {

    for (auto& [name, item] : items_) {
        if (!item) continue;

        if (item->IsGet()) {
            //スロットの方で描画するので抜ける
            continue;
        }

        //使うべきステージじゃないときに使っていたら描画しない
        if (item->IsUsed() && !item->IsUseStage()) {
            continue;
        }

        item->Draw(false, camera);

    }
}


std::shared_ptr<Item> ItemManager::GetItem(const std::string& name) {
    auto it = items_.find(name);
    if (it != items_.end()) {
        return it->second;
    }
    return nullptr;
}


const std::shared_ptr<Item> ItemManager::RaycastHitItem(RaySprite& raySprite) {

    for (auto& [name, item] : items_) {
        if (!item) continue;

        // すでに取得済み,または使用済みアイテムはレイキャスト（クリック判定）の対象外にする
        if (item->IsGet() || item->IsUsed()) continue;

        const uint32_t id = item->GetObjectID();

        if (id == 0) { continue; }

        if (id == ObjectManager::GetInstance()->GetHoverID() || raySprite.Intersect(item.get())) {
            raySprite.CanSelect(item.get());
            if (InputBind::IsClick()) {
                return item;
            }
        }
    }

    return nullptr;

}

bool ItemManager::UseItemFromSlot(const Vector3& startPos, const Vector3& endPos, const char* name, const WorldTransform* parent)
{
    auto item = GetItem(name);

    if (InputBind::IsClick()) {
        if (itemSlotPtr_->CanUseItem(item)) {
            item->SetStartEndPos(startPos, endPos);
            if (parent) {
                item->SetParent(parent);
            }
            return true;
        };
    }
    return false;
}

void ItemManager::ResetItemFormSlot(const std::string& name)
{
    auto item = GetItem(name);
    itemSlotPtr_->ResetAndRemoveFromSlot(item);

}
