#pragma once

#include"Collider.h"
#include <memory>
#include"Object3d.h"

class AmenRa : public Collider {
public:
    
    /// @brief コンストラクタ
    AmenRa();
    /// @brief デストラクタ
    ~AmenRa();
    /// @brief 初期化処理
    void Initialize();
    /// @brief 更新処理
    void Update();
    /// @brief 描画処理
    void Draw();
    /// @brief 衝突判定
    /// @param collider　コライダー 
    void OnCollision(Collider* collider) override;
private:
    /// @brief オブジェクト
    std::unique_ptr<Object3d> object_ = nullptr;

};
