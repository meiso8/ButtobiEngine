#pragma once

#include"../Field/Field.h"
#include "../Building/Building.h"
#include"../World/World.h"
#include<memory>

class BackGround
{
private:
    /// @brief 世界オブジェクト
    std::unique_ptr<World>world_ = nullptr;
    /// @brief 床オブジェクト
    std::unique_ptr<Field>field_ = nullptr;
    /// @brief 建物オブジェクト（当たり判定込み）
    std::unique_ptr<Building>building_ = nullptr;
public:
    /// @brief コンストラクタ
    BackGround();
    /// @brief 初期化処理
    void Initialize();
    /// @brief 更新処理
    void Update();
    /// @brief 描画処理（フィールド以外）
    void Draw();
    /// @brief フィールドの描画処理
    void DrawField();
    /// @brief メジェド出現時の更新処理
    void UpdateApperMedjed();
    /// @brief 建物の取得
    /// @return 建物クラス（当たり判定込み）
    Building* GetBuilding() {
        return building_
            .get();
    };
};

