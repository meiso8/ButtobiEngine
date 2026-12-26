#pragma once
#include<memory>
#include"WorldTransform.h"

class Object3d;

class Feather
{
public:
    /// @brief コンストラクタ
    Feather();
    /// @brief デストラクタ
    ~Feather();
    /// @brief 初期化処理
    void Initialize();
    /// @brief 更新処理
    void Update();
    /// @brief 描画処理
    void Draw();
    void SetParent(const WorldTransform& parent);
private:
    /// @brief オブジェクト
    std::unique_ptr<Object3d> object_ = nullptr;
};

