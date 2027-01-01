#include "Balance.h"
#include"ModelManager.h"
#include"Model.h"
#include"Sound.h"

namespace {
    //操作数
    constexpr int kMaxCount = 3;
    //左天秤
    constexpr int kFirstLeftCount = 1;
    //右天秤
    constexpr int kFirstRightCount = 1;
    //左の重さ 500g
    constexpr int kFirstLeftWight = 500;
    //右の重さ 500g
    constexpr int kFirstRightWight = 500;
}

Balance::Balance()
{
    Model* model = ModelManager::LoadModelAndGet("Resource/Models/Balance/Balance.gltf");
    aniObj_ = std::make_unique<AnimationObject3d>();

    aniObj_->Create();
    aniObj_->SetMeshAndMaterial(model);
    aniObj_->SetUseOutLine(true);
    aniObj_->SetTemperature(0.1f);
    aniObj_->SetModelAndLoadAnimation(model);

    SetCollisionAttribute(CollisionTag::GetTag("Wall"));

    // プレイヤーと衝突
    SetCollisionMask(CollisionTag::GetTag("Player"));

    SetAABB({ { -1.0f, 0.0f, -0.25f },{ 1.0f, 0.5f, 0.25f } });
    SetWorldMatrix(aniObj_->GetWorldTransform().matWorld_);

    for (int i = 0; i < dishColliders_.size(); ++i) {
        dishColliders_[i] = std::make_unique<Collider>();
        dishColliders_[i]->SetCollisionAttribute(CollisionTag::GetTag("Wall")| CollisionTag::GetTag("Balance"));
        // プレイヤーと衝突
        dishColliders_[i]->SetCollisionMask(CollisionTag::GetTag("Player"));
        dishColliders_[i]->SetAABB(AABB{ .min = { -0.5f,-0.25f,-0.5f },.max = { 0.5f,0.5f,0.5f } });
        dishColliders_[i]->SetWorldMatrix(dishTransforms_[i].matWorld_);
        
    }
}

Balance::~Balance()
{
    for (auto& worldTransfrom : dishTransforms_) {
        worldTransfrom.parent_ = nullptr;
    }
}

void Balance::Initialize()
{
    aniObj_->Initialize();
    aniObj_->SetTranslate({ 0.0f,0.0f,20.0f });
    aniObj_->SetRotate({ 0.0f,Math::kPi,0.0f });
    aniObj_->SetAnimation("Idle");
    aniObj_->Update();
    aniObj_->UpdateAniTimer(false);

    //操作数
    count_ = 0;

    //左天秤
    dishCounts_[Balance::DishType::Left] = kFirstLeftCount;
    //右天秤
    dishCounts_[Balance::DishType::Right] = kFirstRightCount;
    //左の重さ
    wights_[Balance::DishType::Left] = kFirstLeftWight;
    //右の重さ
    wights_[Balance::DishType::Right] = kFirstRightWight;

    isGameOver_ = false;
    isGameClear_ = false;
    //熱い心臓を得たか
    hasGotHotHeart_ = false;

    dishTransforms_[Balance::DishType::Left].Initialize();
    dishTransforms_[Balance::DishType::Right].Initialize();
    dishTransforms_[Balance::DishType::Left].matWorld_ = aniObj_->GetWorldJointMatrix("Dish_L");
    dishTransforms_[Balance::DishType::Right].matWorld_ = aniObj_->GetWorldJointMatrix("Dish_R");
}

void Balance::Update()
{

    aniObj_->Update();
    aniObj_->UpdateAniTimer(false);

    dishTransforms_[Balance::DishType::Left].matWorld_ = aniObj_->GetWorldJointMatrix("Dish_L");
    dishTransforms_[Balance::DishType::Right].matWorld_ = aniObj_->GetWorldJointMatrix("Dish_R");
}

void Balance::Draw()
{
    aniObj_->Draw();
}

void Balance::OnCollision(Collider* collider)
{
}

void Balance::Add(DishType type, const int weight)
{
    count_++;
    dishCounts_[type]++;
    wights_[type] += weight;

    Judge();
}

void Balance::Remove(DishType type, const int weight, bool isHotHeart)
{
    count_++;
    dishCounts_[type]--;
    wights_[type] -= weight;
    if (isHotHeart) {
        hasGotHotHeart_ = true;
    }
    Judge();
}


void Balance::Judge()
{

    UpdateAnimation();

    if (isGameClear_) {
        //正解したら早期リターン
        return;
    }

    if (count_ > kMaxCount) {
        isGameOver_ = true;
    }

    if (0 >= dishCounts_[Balance::DishType::Left] || 0 >= dishCounts_[Balance::DishType::Right]) {
        isGameOver_ = true;
    }


    Sound::PlaySE(SoundFactory::BELL);

    if (wights_[Balance::DishType::Left] < wights_[Balance::DishType::Right]) {
        //右に傾く
        isGameOver_ = true;
    }

    if (count_ == kMaxCount && !isGameOver_ && hasGotHotHeart_) {
        //三回目の操作の時
        isGameClear_ = true;
    }
}

void Balance::UpdateAnimation()
{
    if (wights_[Balance::DishType::Left] == wights_[Balance::DishType::Right]) {
        if (aniObj_->GetCurrentAnimation() == "Swing") {
            aniObj_->SetAnimation("Idle");
        } else {
            aniObj_->SetAnimation("Swing");
        }
        //釣り合う
    } else if (wights_[Balance::DishType::Left] > wights_[Balance::DishType::Right]) {
        //左に傾く
        aniObj_->SetAnimation("R_UP");
    } else if (wights_[Balance::DishType::Left] < wights_[Balance::DishType::Right]) {
        //右に傾く
        aniObj_->SetAnimation("L_UP");
    }

}
