#pragma once

#include"Block/Block.h"

class AnubisBlockMap
{
public:
    /// @brief ブロックの色
    enum BlockColor {
        kRed,
        kBlue,
        kCyan,
        kGreen,
        kBlockColors,
    };
public:
    /// @brief コンストラクタ
    AnubisBlockMap();
    /// @brief 初期化処理
    void Initialize();
    /// @brief オブジェクトをObjectManagerに登録する関数
    void Register();
    /// @brief 更新処理
    void Update();
    /// @brief 描画処理
    void Draw();
    /// @brief クリア判定を返す関数
    /// @return クリア判定
    const bool& IsClear() { return isClear_; };
    /// @brief 押し込まれたブロックをリセットする関数
    void ResetPushMap();
    /// @brief RayCastとの衝突を得る関数
    /// @param raySprite raySpriteクラスを参照渡しする
    void RayCastHit(RaySprite& raySprite);
    /// @brief クリアしたときの処理
    void ClearSet();
   /// @brief ブロックマップを得る
   /// @return 
   const std::array< std::unique_ptr<Block>, kBlockColors>& GetMap() { return blocks_; }
private:
    /// @brief カラーを紐づける
    std::map<BlockColor, Vector4>colorMap_;
    /// @brief ブロック
    std::array< std::unique_ptr<Block>, kBlockColors>blocks_;
    /// @brief 正解の順番
    std::vector<int> correctOrder_ = { kBlue, kGreen, kCyan, kRed };
    /// @brief 実際に糞だ順番
    std::vector<int> steppedOrder_;
    /// @brief クリアフラグ
    bool isClear_ = false;
};

