#pragma once
class TextureFactory
{
public:
    enum Handle {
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
        // 数字
        NUMBERS,
 
        //パズル　
        NONE,

        PUZZLE,
        PUZZLE1,
        PUZZLE_NUM,
        PUZZLE_FRAME,

        SKIP,
        TITLE,
        CREDIT,
        BUTTON_EXIT,
        BUTTON_START,


        BUTTON_BACK_TO_GAME,
        BUTTON_BACK_TO_TITLE,

        TEST3,
        //床にちりばめられしヒエログリフ達
        GLYPH_NB,
        GLYPH_SM,
        GLYPH_HT,
        GLYPH_H,
        // spdtの暗号
        HIERO_S,
        HIERO_P,
        HIERO_D,
        HIERO_T,

        BD_HUNEFER,

        ENDING1,
        ENDING2,

        SLOT,
        EYE,

        WORLD,
        SKYBOX_TEX,
        BEAM,
        WATER_TEXTURE,

        FIRE,

        //N　波
        GLYPH_N,

        UI_A,
        UI_L,
        UI_LB,
        UI_R,
        UI_RB,
        UI_X,

    
        ARROW,
        FOOT_PRINT,
        MELT_GLASS,
        NORMAL_GLASS,
        MUSIC,

        //手
        HAND,
        MUSIC_HINT,
        WEB_SITE,
        //サーモグラフィーUI
        UI_THERMOGRAPHY,
        //スカイボックスのくもり
        SKYBOX_CLOUD_TEX,
        // ======================
        TEXTURES,
    };

   
    /// @brief テクスチャ一括ロード
    static void Load();
};

