#pragma once
#include"Object3d.h"
#include"Collider.h"

class ParticleEmitter;
class RaySprite;
class Bastet :public Collider
{
public:
    /// @brief コンストラクタ
    Bastet();
    /// @brief 初期化処理
    void Initialize();
    /// @brief 更新処理
    void Update();
    /// @brief 描画処理
    void  Draw();
    /// @brief バステトのロード
    /// @param tagName jsonFile名を入れる
    void LoadMap(const std::string& tagName = "MeltStage_BastetStep");
    /// @brief 衝突判定
    /// @param collider　コライダー 
    void OnCollision(Collider* collider) override;
    /// @brief Rayとの衝突判定
    /// @param raySprite RaySpriteの参照を渡す
    void RayCastHit(RaySprite& raySprite);
private:
    /// @brief パーティクルの作成をするがこれは包含で作らない方がよいため、★★★後で変更出来たらと思う。
    void CreateParticle();
private:
    /// @brief オブジェクト
    std::unique_ptr<Object3d> obj_ = nullptr;
    /// @brief エミッター
    std::unique_ptr<ParticleEmitter>particleEmitter_ = nullptr;
    /// @brief 足跡
    std::vector<EulerTransform> footSteps_;
    /// @brief 出現フラグ
    bool isAppear_ = false;
    /// @brief 足跡出現タイマー
    float footStepTimer_  = 0.0f;
    /// @brief ステップ数
    uint32_t step_ = 0;
    /// @brief 読み込むjsonFile名
    std::string jsonFileName_ = "MeltStage_BastetStep";

};

