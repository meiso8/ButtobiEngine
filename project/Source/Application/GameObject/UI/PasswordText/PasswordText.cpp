#include "PasswordText.h"
#include"FreeTypeManager/FreeTypeManager.h"
#include"Sprite.h"
#include"Input.h"
#include"SoundManager/SoundManager.h"
#include"InputBind.h"
#include"Sound.h"



bool PasswordText::isActive_ = true;
PasswordText::PasswordText()
{
    uint32_t meiryob = FreeTypeManager::CreateFace("Resource/Fonts/meiryob.ttc", 0);
    uint32_t handle = FreeTypeManager::CreateFace("Resource/Fonts/NotoSansEgyptianHieroglyphs-Regular.ttf", 0);

    infoText_.Initialize(meiryob);

    float width = static_cast<float>(Window::GetClientWidth());
    float height = static_cast<float>(Window::GetClientHeight());


    //情報テキストa
    infoText_.SetString(U"サイトからチケットを購入してください");
    infoText_.SetPosition({ width*0.5f, 256 });
    infoText_.SetColor({ 1, 1, 1, 1 });
    infoText_.SetAlign(Text::TextAlign::Center);
    infoText_.SetBlendMode(BlendMode::kBlendModeNormal);


    webSprite_ = std::make_unique<Sprite>();
    webSprite_->Create(TextureFactory::WEB_SITE, { width * 0.5f,height*0.5f });
    webSprite_->SetAnchorPoint({ 0.5f,0.5f });

    //ネットワーク
    netWork_ = std::make_unique<Network>();
}

void PasswordText::Initialize()
{
    netWork_->Initialize();
    isUnLock_ = false;
    isActive_ = false;
}

void PasswordText::Update()
{

    if (!isActive_) {
        //非アクティブの時はreturn
        return;
    }
    if (isUnLock_) {
        //ロックが解除されたら今後処理を行わない
        isActive_ = false;
        return;
    }

    if (IsCollision(*webSprite_, *curPosPtr_)) {
        webSprite_->SetColor({ COLOR::RED });

        if (InputBind::IsClick()) {
            //ウェブサイトを起動する
            netWork_->OnButtonClicked();
        }
    } else {
        webSprite_->SetColor({ COLOR::WHITE });
    }


    if (!isUnLock_) {
        if (netWork_->GetIsTicketGet()) {
            //成功音
            SoundManager::PlayCorrectSE();
            isUnLock_ = true;
            //Windowを最前面にする
            Window::SetForegroundFlag(true);
        }
    }

}

void PasswordText::Draw()
{
    if (!isActive_) {
        return;
    }

    Sprite::PreDraw();
    webSprite_->Draw();
    infoText_.Draw();


}
