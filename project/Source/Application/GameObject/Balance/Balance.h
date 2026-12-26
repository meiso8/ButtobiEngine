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

    Balance();
    ~Balance();
    void Initialize();
    void Update();
    void Draw();
    void OnCollision(Collider* collider) override;
    void Register();
    bool GetIsGameOver() { return isGameOver_; };
    bool GetIsGameClear() { return isGameClear_; };
    void Add(DishType type, const int weight);
    void Remove(DishType type, const int weight, bool isHotHeart);
    const Matrix4x4* GetMat(DishType type) { return &dishMat_[type]; };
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
    std::array<Matrix4x4, 2>dishMat_{};
private:
    void Judge();
    void UpdateAnimation();
};

