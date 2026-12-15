#pragma once

#include<memory>
#include"Vector2.h"
#include"Vector4.h"

class Sprite;

class Skip
{

public:
    Skip();
    ~Skip();
    void Initialize();
    void Draw();
    void SetIsDraw(const bool flag) { isSkipDraw_ = flag; }
    bool GetIsSkipDraw() { return isSkipDraw_; }
    void SetPos(const Vector2& pos);
    void SetColor(const Vector4& color);
    bool IsHitSprite(const Vector2& pos);
private:
    bool isSkipDraw_ = false;
    std::unique_ptr<Sprite> skipSprite_ = nullptr;
};

