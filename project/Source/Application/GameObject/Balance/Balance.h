#pragma once
#include"../System/Collider.h"
#include"AnimationObject3d.h"
#include"Matrix4x4.h"

class Balance :public Collider
{
public:
    enum  DishType {
        Left,
        Right,
    };
    /// @brief コンストラクタ
    Balance();
    /// @brief デストラクタ
    ~Balance();
    /// @brief 初期化処理
    void Initialize();
    /// @brief 更新処理
    void Update();
    /// @brief 描画処理
    void Draw();
    /// @brief 衝突判定
    /// @param collider 
    void OnCollision(Collider* collider) override;

    /// @brief ゲームオーバーフラグ
    /// @return ゲームオーバーかどうか
    bool GetIsGameOver() { return isGameOver_; };
    /// @brief ゲームクリアフラグ
    /// @return ゲームクリアかどうか
    bool GetIsGameClear() { return isGameClear_; };
    /// @brief 天秤にアイテムを乗せる処理
    /// @param type タイプ
    /// @param weight 重さ
    void Add(DishType type, const int weight);
    /// @brief 天秤からアイテムを取る処理
    /// @param type タイプ
    /// @param weight 重さ
    /// @param isHotHeart　熱い心臓フラグ 
    void Remove(DishType type, const int weight, bool isHotHeart);
    /// @brief ワールドトランスフォームを得る
    /// @param type 右か左かのお皿
    /// @return ワールドトランスフォーム
    const WorldTransform& GetTransform(DishType type) { return dishTransforms_[type]; };
    /// @brief 皿のコライダー
    /// @return 
    const std::array<std::unique_ptr<Collider>, 2>& GetDishColliders() { return dishColliders_; };
private:
    std::unique_ptr<AnimationObject3d> aniObj_ = nullptr;
    //操作数
    int count_ = 0;
    std::array<int, 2>dishCounts_;
    std::array<int, 2>wights_;
    //ゲームオーバーフラグ
    bool isGameOver_ = false;
    //ゲームクリアフラグ
    bool isGameClear_ = false;
    //熱い心臓を得たか
    bool hasGotHotHeart_ = false;
    std::array<WorldTransform, 2>dishTransforms_{};
    std::array<std::unique_ptr<Collider>, 2>dishColliders_{};
private:
    void Judge();
    void UpdateAnimation();
};

