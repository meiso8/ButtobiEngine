#include "Skip.h"
#include"Sprite.h"

Skip::Skip()
{
    skipSprite_ = std::make_unique<Sprite>();
    skipSprite_->Create(TextureFactory::Handle::SKIP, { static_cast<float>(Window::GetClientWidth()) - 128.0f - 64.0f,  static_cast<float>(Window::GetClientHeight()) - 64.0f });
    skipSprite_->SetAnchorPoint({ 0.5f, 0.5f });
    skipSprite_->SetColor({ 1.0f,1.0f,1.0f,1.0f });
}

Skip::~Skip()
{
}

void Skip::Initialize()
{
    isSkipDraw_ = false;
    skipSprite_->SetColor({ 1.0f,1.0f,1.0f,1.0f });
}

void Skip::Draw()
{
    if (isSkipDraw_) {
        skipSprite_->Draw();
    }
}

void Skip::SetPos(const Vector2& pos)
{
    skipSprite_->SetPosition(pos);
}

void Skip::SetColor(const Vector4& color)
{
    skipSprite_->SetColor(color);
}

bool Skip::IsHitSprite(const Vector2& pos)
{

    //Spriteとposとの当たり判定
    if (IsCollision(*skipSprite_, pos)) {
        skipSprite_->SetColor({ 1.0f,0.0f,0.0f,1.0f });
        return true;
    } else {
        skipSprite_->SetColor({ 1.0f,1.0f,1.0f,1.0f });
        return false;
    }
}
