#include "Gate.h"
#include"ModelManager.h"
#include"Model.h"
#include"Sound.h"
#include"FlagManager/FlagManager.h"

Gate::Gate()
{
    Model* model = ModelManager::LoadModelAndGet("Resource/Models/Gate/gate.gltf");

    aniObj_ = std::make_unique<AnimationObject3d>();

    aniObj_->Create();
    aniObj_->SetTemperature(0.2f);
    if (model) {
        aniObj_->SetMeshAndMaterial(model);
        aniObj_->SetModelAndLoadAnimation(model);
    }

    SetWorldMatrix(aniObj_->GetWorldTransform().matWorld_);
    //AABBを設定（仮のサイズ）
    SetAABB({ { -0.75f, 0.0f, -0.25f },{ 0.75f, 2.0f, 0.25f } });


}

void Gate::Initialize()
{

    canOpen_ = false;
    isHitSensor_ = false;
    isOpen_ = false;

    aniObj_->Initialize();
    aniObj_->SetTranslate({ -1.0f,0.0f,0.0f });
    aniObj_->SetRotate({ 0.0f,Math::kPi,0.0f });
    aniObj_->SetAnimation("Idle");
    aniObj_->RegisterObject();

    SetCollisionAttribute(CollisionTag::GetTag("Wall"));

    SetCollisionMask(
        CollisionTag::GetTag("Player")
        | CollisionTag::GetTag("Enemy"));

}
void Gate::Update()
{
    const auto animationName = aniObj_->GetCurrentAnimation();

    if (canOpen_) {

        if (isHitSensor_) {
            //センサーにヒットしたとき

            if (animationName == "Open") {
                //開き終わったら衝突判定を解除する方向に
                if (aniObj_->IsAnimEnd()) {
                    //アニメーション終了時
                    if (!isOpen_) {
                        //開くアニメーション終了時　オープン
                        if (!FlagManager::HasFlag("isOpenGate")) {
                            Sound::PlayOriginSE(SoundFactory::CORRECT);
                            FlagManager::SetFlag("isOpenGate");
                        }
                      
                        isOpen_ = true;
                    }
                }

            } else {
                //アイドル状態かクローズアニメーションの時
                //音声を鳴らす
                Sound::PlayOriginSE(SoundFactory::GATE);
                //アイドル状態の時開くアニメーション
                aniObj_->SetAnimation("Open");
            }

        } else {
            //Hitセンサーから離れた

            if (animationName == "Open") {
                aniObj_->SetAnimation("Close");

            } else {

                if (animationName == "Close"&& aniObj_->IsAnimEnd()) {
                    aniObj_->SetAnimation("Idle");
                }
                //閉じるアニメーション終了時クローズ
                isOpen_ = false;
               
            }
        }

    }

    // 開いているときのコライダー設定。
    if (isOpen_) {
        SetCollisionAttribute(CollisionTag::GetTag("unKnown"));
    } else {
        SetCollisionAttribute(CollisionTag::GetTag("Wall"));
    }

    aniObj_->Update();
    //アニメーション ループしない
    aniObj_->UpdateAniTimer(false);

}

void Gate::Draw()
{
    aniObj_->Draw();
}

void Gate::OnCollision(Collider* collider)
{

}
