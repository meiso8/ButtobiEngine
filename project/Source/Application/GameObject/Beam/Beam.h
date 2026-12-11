#pragma once
#include<Object3d.h>
#include"BeamObject3d.h"
#include"LineObject3d.h"
#include"Line.h"

#include "ParticleEmitter.h"

class Beam
{
public:
    /// @brief ビームタイプ
    enum BeamType {
        kEnemy,
        kPlayer,
    };
public:
    /// @brief コンストラクタ
    Beam();
    /// @brief デストラクタ
    ~Beam();
    /// @brief 初期化処理
    void Initialize();
    /// @brief 更新処理
    void Update();
    /// @brief 描画処理
    void Draw();
    /// @brief ショット
    /// @param target ターゲット
    /// @param type ビームタイプの設定
    /// @param startPos 始点
    /// @param parent 親の有無（ポインタ）
    void Shot(const Vector3& target, const  BeamType& type, const Vector3& startPos, const Matrix4x4* parent);
    /// @brief アクティブフラグの取得関数
    /// @return アクティブかどうか
    bool GetIsActive() { return isActive_; };
    /// @brief ビームタイプの取得
    /// @return　ビームタイプ 
    BeamType& GetBeamType() { return type_; };
    /// @brief レイの取得
    /// @return レイ
    const Ray& GetRay() { return ray_; }
private:
    /// @brief オブジェクトの行進
    void UpdateObject();
    /// @brief パーティクルの作成　
    void CreateParticle();
    /// @brief スタート位置の取得関数
    /// @return 親がいれば親の座標、いなければtargetP_.startPosを返す
    Vector3 GetStartPos();
private:
    /// @brief 親のポインタ
    const Matrix4x4* parent_ = nullptr;


    /// @brief Point構造体
    struct Point
    {
        Vector3 startPos;
        Vector3 endPos;
    };

    /// @brief 現在のポイント
    Point currentP_ = { 0.0f };
    /// @brief ターゲットポイント
    Point targetP_ = { 0.0f };

    /// @brief ビームタイプ
    BeamType type_;
    /// @brief Ray
    Ray ray_;

    /// @brief Beamを所持する
    std::unique_ptr<Primitive>beam_ = nullptr;
    /// @brief オブジェクトを所持
    std::unique_ptr<BeamObject3d> object3d_ = nullptr;

#ifdef _DEVELOP
    /// @brief デバック用ラインオブジェクト
    std::unique_ptr<LineObject3d> lineObj_ = nullptr;

#endif
    /// @brief　エミッター
    std::unique_ptr<ParticleEmitter> emitter_ = nullptr;


    /// @brief アクティブフラグ
    bool isActive_ = false;
    /// @brief 生存タイマー
    float lifeTimer_ = 0.0f;

};

