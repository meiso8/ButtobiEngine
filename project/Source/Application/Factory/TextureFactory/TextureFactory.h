#pragma once
class TextureFactory
{
public:
    enum Handle {
        //===========よく使用するテクスチャ集============
        //1x1
        WHITE_1X1,
        //UVチェッカー
        UV_CHECKER,
        //サークル
        CIRCLE,
        //グラデーション線
        GRADATION_LINE,
        //ノイズ
        NOISE0,
        NOISE1,

        //===========ゲーム内で用いる============
        //タイトル文字
        TITLE,
        // 数字
        NUMBERS,
        //汎用的なメモ用紙（何も書いていない）　
        NONE,
        //-------------//パズル//-------------------
        //パズル
        PUZZLE,
        PUZZLE1,
        //パズルの数字表記
        PUZZLE_NUM,
        //フレーム
        PUZZLE_FRAME,
        //-------------//UI//-------------------

        //スキップUI
        SKIP,
        //興味がないので帰るボタン
        BUTTON_EXIT,
        //スタートボタン
        BUTTON_START,
        //ゲームに戻るボタン
        BUTTON_BACK_TO_GAME,
        //タイトルに戻るボタン
        BUTTON_BACK_TO_TITLE,

        //ウェブサイト案内
        WEB_SITE,

        //-------------//Rayと当たった時のUI//-------------------
        //目
        EYE,
        //手
        HAND,

        //-------------//コントローラーUI//-------------------
        UI_A,
        UI_L,
        UI_LB,
        UI_R,
        UI_RB,
        UI_X,
        //サーモグラフィーUI
        UI_THERMOGRAPHY,

        //アイテムスロット
        SLOT,

        //=================//オブジェクトのテクスチャ//==================
     
        //壁のヒエログリフをテスト描画している
        TEST3,
        //床にちりばめられしヒエログリフ達
        GLYPH_NB,
        GLYPH_SM,
        GLYPH_HT,
        GLYPH_H,
        GLYPH_N,
        // spdtの暗号
        HIERO_S,
        HIERO_P,
        HIERO_D,
        HIERO_T,
        //パピルス
        BD_HUNEFER,

        //ビーム
        BEAM,
        //水テクスチャ
        WATER_TEXTURE,
        //炎
        FIRE,
        //-------------//ヒント用//-------------------
        //矢印
        ARROW,
        //足跡
        FOOT_PRINT,
        //-------------//グラス//-------------------
        //溶けたグラス
        MELT_GLASS,
        //ノーマルグラス
        NORMAL_GLASS,
        //-------------//楽譜//-------------------
        //楽譜
        MUSIC,
        //楽譜ヒント
        MUSIC_HINT,

        //-------------//世界//-------------------
        //世界
        WORLD,
        //スカイボックス
        SKYBOX_TEX,
        //スカイボックスのくもり
        SKYBOX_CLOUD_TEX,

        // ========ED==============
        ENDING1,
        ENDING2,
        //クレジットここは後でフォントシステムによって変更したい。
        CREDIT,

        // ======================
        TEXTURES,
    };


    /// @brief テクスチャ一括ロード
    static void Load();
};

