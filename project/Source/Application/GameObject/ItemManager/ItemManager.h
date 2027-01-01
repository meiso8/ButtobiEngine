#pragma once
#include<memory>
#include<unordered_map>
#include"Vector3.h"
#include"../../GameObject/Item/Item.h"

class RaySprite;

class Camera;
class ItemSlot;

class ItemManager {
public:

    ~ItemManager();
    /// @brief コンストラクタ
    ItemManager();
    void SetItemSlotPtr(ItemSlot* itemSlotPtr) { itemSlotPtr_ = itemSlotPtr; };
    /// @brief 初期化
    void Init();
    /// @brief 更新
    void Update();
    /// @brief 描画関数
    /// @param camera カメラ
    void Draw(Camera& camera);

    /// @brief アイテム取得関数
    /// @param name アイテム名
    /// @return アイテム
    std::shared_ptr<Item> GetItem(const std::string& name);

    /// @brief アイテムの生成
    /// @param itemNames アイテム名を入れる
    void GenerateItems(const std::vector<std::string>& itemNames);

    /// @brief アイテムがレイにヒットしているかを判定する関数
    /// @param raySprite レイスプライトクラスを入れる
    /// @return item
    const std::shared_ptr<Item> RaycastHitItem(RaySprite& raySprite);
    /// @brief アイテムスロットからアイテムを使う関数
    /// @param startPos 置きたい始点位置
    /// @param endPos 置きたい終点位置
    /// @param name アイテム名
    /// @param parent 親を付けたければ
    /// @return 設定できたか
    bool UseItemFromSlot(const Vector3& startPos, const Vector3& endPos, const char* name, const WorldTransform* parent= nullptr);
    /// @brief アイテムをリセットする
    /// @param itemNames アイテム名を入れる
    void ResetItemFormSlot(const std::string& name);
private:
    /// @brief アイテムの辞書登録
    std::unordered_map<std::string, std::shared_ptr<Item>> items_;
     ItemSlot* itemSlotPtr_ = nullptr;
};
