#pragma once
#include"Collider.h"
#include"Object3d.h"
#include<memory>

class Item :public Collider {
public:
    /// @brief コンストラクタ　
    Item();
    /// @brief デストラクタ　default
    virtual ~Item();
    /// @brief 初期化処理
    virtual void Init();
    /// @brief 更新処理 Itemはobject->Updateのみ
    virtual void Update();
    /// @brief 描画処理
    /// @param useItemCamera　アイテムカメラを使うかどうかのフラグ 
    /// @param camera カメラ
    virtual void Draw(const bool useItemCamera, Camera& camera);
    /// @brief 使用時の効果　純粋仮想関数
    virtual void Use() = 0;
    /// @brief 取得時の効果　純粋仮想関数
    virtual void Get() = 0;
    /// @brief 使用したときのベース
    void BaseUse();

    /// @brief 他のアイテムと組み合わせたときの処理
    /// @param other 他のアイテム
    /// @return アイテムを返す
    virtual std::shared_ptr<Item> CombineWith(const std::shared_ptr<Item>& other) {
        return nullptr; // デフォルトは組み合わせ不可 
    }

    /// @brief 衝突時判定
    /// @param collider 
    void OnCollision(Collider* collider)override;

    // =========// 座標コーナー //========
    /// @brief ワールドトランスフォームを取得する
    /// @return ワールドトランスフォーム
    Vector3 GetWorldPosition() const {
        return object_->GetWorldTransform().GetWorldPosition();
    };
    virtual void SetParent(const WorldTransform *parent) {
        object_->GetWorldTransform().Parent(*parent);
    }
    void SetGenerateTransform(const Vector3& pos) {
        if (IsGet()||IsUsed()) {
            return;
            //既に取得済みまたは使用済みなら設定しない。
        }
        SetTranslate(pos);
    }
    // =========// 座標コーナー //========

    /// @brief オブジェクトのトランスフォームの初期化とスタートポジジョンを設定する。
    void SettingForGetAnimation();

    /// @brief 始点と終点を設定する
    /// @param start 始点
    /// @param end 終点
    void SetStartEndPos(const Vector3& start, const Vector3& end);


    bool IsUsed() { return isUsed_; };
    bool IsGet() { return isGet_; };
    bool IsGetAnimEnd() { return isAnimEnd_; }
    bool IsMelt() { return isMelt_; };
    /// @brief 使用するステージかどうかを返す
    /// @return 使用するステージかどうか
    bool IsUseStage();
    /// @brief アイテムの名前を得る
    /// @return アイテム名
    const std::string& GetName() { return name_; };
    /// @brief アニメーションタイマーのゲッター
    /// @return タイマー
    const float GetAniTimer() { return aniTimer_; }

    /// @brief ゲットアニメーション
    /// @param screenPos スクリーン座標
    /// @param matInverseVPV インバースVPV
    void UpdateGetAnimation(const Vector2& screenPos, const Matrix4x4& matInverseVPV);
    /// @brief オブジェクトIDをゲットする
    /// @return 
    const uint32_t GetObjectID();
    /// @brief カラー設定
    /// @param color 
    void SetColor(const Vector4& color) { object_->SetColor(color); };
protected:
    /// @brief Itemごとのコンストラクタでの初期設定
    /// @param modelName　モデルのファイル名 
    /// @param itemName 　アイテム名
    /// @param description アイテムので詰名
    /// @param useStage 使用ステージ
    /// @param temperature 温度
    /// @param lightMode ライトモード　初期値ハーフ
    /// @param environmentCoefficient 鏡面反射値
    /// @param screenEndSize スクリーン上での終了時サイズ
    void SetObj(
        const std::string& modelName,
        const std::string& itemName,
        const std::string& description,
        const std::string& useStage,
        const float temperature = 0.5f,
        Object3d::LightMode lightMode = Object3d::LightMode::kLightModeHalfL,
        const float environmentCoefficient = 0.0f,
        const float screenEndSize = 0.03125f,
        const float getAnimRotateX = 1.0f);
    /// @brief　フラグとアニメーションタイマーを初期化する
    /// @brief　フラグとアニメーションタイマーを初期化する
    void InitFlagsAndAniTimer();
    /// @brief 始点と終点を初期化する
    void InitStartAndEndPos();
    /// @brief アニメーションタイマーとアニメーション終了フラグを初期化する
    void InitAniTimerAndAnimEndFlag();

    /// @brief アニメーションタイマーの更新
    /// @param endTime 終了時間を入れる
    void UpdateAniTimer(const float& endTime = 4.0f);

    /// @brief 回転
    void GetAnimRotate();
    //スクリーン座標に変換する
    void LerpScreenPosAndScale(const Vector2& screenPos, const Matrix4x4& matInverseVPV);
    /// @brief 始点と終点を得る
    /// @return 始点と終点
    const std::pair<Vector3, Vector3> GetStartEndPos() {
        return{ startPos_,endPos_ };
    };
    void SetRotate(const Vector3& rotate) { object_->SetRotate(rotate); };
    void SetScale(const Vector3& scale) { object_->SetScale(scale); }
    void SetTranslate(const Vector3& translate) { object_->SetTranslate(translate); }

    void SetGlass(const float refraction, const float glassFactor);
    void SetMeltData(const float temperature, const float size, const float time, const float thickness);
    /// @brief 溶けるアニメーション
    /// @param maxMeltTime  最大メルト時間
    void UpdateMelt(const float maxMeltTime);
private:

    //使用フラグ
    bool isUsed_ = false;
    //取得する
    bool isGet_ = false;
    //溶け終わり
    bool isMelt_ = false;

    // アイテムの名前
    std::string name_;
    // アイテムの説明 
    std::string description_;
    // 3Dオブジェクトの参照
    std::shared_ptr<Object3d> object_ = nullptr;
    //使用するステージ
    std::string useStage_ = "unKnown";

    //アニメーションタイマー
    float aniTimer_ = 0.0f;
    //アニメーションの終了
    bool isAnimEnd_ = false;


    //始点
    Vector3 startPos_ = { 0.0f };
    //終点
    Vector3 endPos_ = { 0.0f };
    //スクリーン終了時点のサイズ
    float screenEndSize_ = 0.03125f;

    float getAnimRotateX_ = { 1.0f };

};
