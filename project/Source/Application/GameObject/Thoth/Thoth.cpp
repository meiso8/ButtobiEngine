#include "Thoth.h"
#include"ModelManager.h"
#include"Model.h"
#include"Easing.h"
#include"TimeManager.h"
#include"PrimitiveFactory/PrimitiveFactory.h"
namespace {
    const float kHidePosY_ = -6.2f;

}

Thoth::Thoth()
{
    object_ = std::make_unique<Object3d>();
    object_->Create();
    object_->SetMeshAndMaterial(ModelManager::GetModel("thoth.obj"));
    object_->SetLightMode(Object3d::kLightModeLReflectance);
    object_->SetTemperature(0.0f);
    object_->SetShininess(50.0f);
    //ピカピカ！！
    object_->SetEnvironmentCoefficient(1.0f);

    AABB aabb = { .min = { -1.5f,0.0f,-1.5f },.max = { 1.5f,6.0f,1.5f } };

    SetCollisionAttribute(CollisionTag::GetTag("Wall"));
    SetCollisionMask(CollisionTag::GetTag("Player") | CollisionTag::GetTag("Enemy")); // プレイヤーや壁と衝突

    //サイズに合わせる
    SetAABB(aabb);
    SetWorldMatrix(object_->GetWorldTransform().matWorld_);

    hintWord_ = std::make_unique<Object3d>();
    smtWord_ = std::make_unique<Object3d>();

    hintWord_->Create();
    smtWord_->Create();

    smtWord_->GetWorldTransform().Parent(object_->GetWorldTransform());
    hintWord_->GetWorldTransform().Parent(object_->GetWorldTransform());

    smtWord_->SetMeshAndMaterial(PrimitiveFactory::GetPrimitive(Primitive::kPlane));
    hintWord_->SetMeshAndMaterial(PrimitiveFactory::GetPrimitive(Primitive::kPlane));
    //テクスチャハンドルを入れる

    smtWord_->SetSRVHandle(Texture::AddTextureHandle("Resource/Textures/Glyph/smt.png"));
    hintWord_->SetSRVHandle(Texture::AddTextureHandle("Resource/Textures/Glyph/balance_hint.png"));

    smtWord_->SetTemperature(1.0f);
    hintWord_->SetTemperature(0.375f);

    smtWord_->SetColor({ 0.0f,0.0f,0.0f,0.0f });
    hintWord_->SetColor({ 0.0f,0.0f,0.0f,0.0f });


}

Thoth::~Thoth()
{
}

void Thoth::Initialize()
{
    object_->Initialize();
    auto& transform = object_->GetTransform();
    transform.scale = { 2.0f,2.0f,2.0f };
    transform.translate = { 0.0f,kHidePosY_,11.0f };
    transform.rotate.y = Math::kPi;

    isActive_ = false;
    timer_ = 0.0f;

    hintWord_->Initialize();

    smtWord_->Initialize();

    hintWord_->SetTranslate({ 0.0f,1.0f,0.75f });
    smtWord_->SetTranslate({ 0.0f,1.0f,0.75f });

    hintWord_->SetRotate({ 0.0f, Math::kPi, 0.0f  });
    smtWord_->SetRotate({ 0.0f, Math::kPi, 0.0f });

    smtWord_->SetScale({ 0.5f,0.5f,0.5f });
}

void Thoth::Update()
{
    if (!isActive_) {
        return;
    }


    timer_ += TimeManager::DeltaTime() * 0.25f;
    timer_ = std::clamp(timer_, 0.0f, 1.0f);
    //アクティブだったら上に上がる
    object_->GetTransform().translate.y = Easing::EaseOutQuad(kHidePosY_, 0.0f, timer_);

    object_->Update();


    hintWord_->Update();
    smtWord_->Update();
}

void Thoth::Draw() {

    if (!isActive_) {
        return;
    }

    object_->Draw();
    hintWord_->Draw();
    smtWord_->Draw();
}

void Thoth::OnCollision(Collider* collider) {
    if (collider->GetCollisionAttribute() == CollisionTag::GetTag("Player")) {
        // プレイヤーとぶつかったときの処理（必要なら）
    }

}
