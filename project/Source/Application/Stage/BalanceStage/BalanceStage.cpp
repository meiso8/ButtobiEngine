#include "BalanceStage.h"
#include"TimeManager.h"
#include"DebugUI.h"
#include"Balance/Balance.h"
#include"FlagManager/FlagManager.h"
#include"SoundManager/SoundManager.h"
#include"Feather/Feather.h"
#include"InputBind.h"
#include"../../GameObject/Item/IHeart/IHeart.h"
namespace {
    constexpr float kMeltTime = 20.0f;
}

BalanceStage::BalanceStage()
{
    //天秤
    balance_ = std::make_unique<Balance>();
    //羽
    feather_ = std::make_unique<Feather>();

}

void BalanceStage::Initialize()
{
    //溶け時間
    meltTime_ = 0.0f;
    //溶けフラグ
    isMelt_ = false;

    //天秤の初期化
    balance_->Initialize();
    //羽の初期化
    feather_->Initialize();


}

void BalanceStage::StageTransitionInitialize()
{

    //方針
    const WorldTransform& leftDish = balance_->GetTransform(Balance::DishType::Left);
    const WorldTransform& rightDish = balance_->GetTransform(Balance::DishType::Right);


    //アイテムをそれぞれ入れる。
    feather_->SetParent(leftDish);


    if (!balance_->GetIsGameClear()) {
        //ゲームをクリアしていないものはここを通る。    
        
        //ゲームが進行中の時 アイテムをリセットする
        GetItemManager()->ResetItemFormSlot("ColdHeart");
        GetItemManager()->ResetItemFormSlot("HeavyColdHeart");
        GetItemManager()->ResetItemFormSlot("HotHeart");

        Initialize();

        //あったかい心臓をつ冷たい心臓を1つ
        GetItemManager()->GenerateItems({ "ColdHeart","HeavyColdHeart","HotHeart" });

        auto hotHeart = GetItemManager()->GetItem("HotHeart");
        if (hotHeart) {
            hotHeart->SetParent(&rightDish);
        }
    }

    //ステージのロード
    LoadAndCreateObject("BalanceStage_objectEditor");

    GetMemoManager()->GenerateMemos({});

    GetPlayer()->Init({ 0.0f, 0.0f, -10.0f });


}

void BalanceStage::Update()
{

#ifdef _DEVELOP

    ImGui::Begin("Game");
    ImGui::Checkbox("isMelt", &isMelt_);
    static bool isLeft = false;
    ImGui::Checkbox("isLeft", &isLeft);
    Balance::DishType type = isLeft ? Balance::DishType::Left : Balance::DishType::Right;
    static int weight = 0;

    ImGui::SliderInt("weight", &weight, 0, 5);
    if (ImGui::Button("Add")) {
        balance_->Add(type, weight);
    }
    static bool isHotHeart = false;
    ImGui::Checkbox("isHotHeart", &isHotHeart);

    if (ImGui::Button("Remove")) {
        balance_->Remove(type, weight, isHotHeart);
    }

    ImGui::End();
#endif

    if (!balance_->GetIsGameOver() && !balance_->GetIsGameClear()) {
        //ゲームが進行中の時
        auto hotHeart = GetItemManager()->GetItem("HotHeart");
        if (hotHeart) {
            if (hotHeart->IsGet()) {
                auto heart = dynamic_cast<IHeart*>(hotHeart.get());
                //左の天秤皿から心臓を取る
                balance_->Remove(Balance::DishType::Right, heart->GetMass(), true);

            }

        }
    }

    //溶けちゃうよ～
    if (isMelt_) {

        meltTime_ += TimeManager::DeltaTime();
        meltTime_ = std::min(meltTime_, kMeltTime);

        for (auto& obj : GetObjectSet()) {
            //アヌビス神の像が溶けちゃう！
            if (obj->obj_->GetObjectName() == "Anubis") {
                obj->obj_->SetMeltDataTime(meltTime_);
            }
        }
    }

    if (balance_->GetIsGameClear()) {
        if (!FlagManager::HasFlag("ClearBalance")) {
            FlagManager::SetFlag("ClearBalance");
            //正解音を鳴らす
            SoundManager::PlayCorrectSE();
        }
    }

    if (balance_->GetIsGameOver()) {
        //ゲームオーバー時
        if (!isMelt_) {
            //溶けちゃう
            isMelt_ = true;
        }
        //ダメージ食らう。
        GetPlayer()->OnCollisionEnemy(10);
    }

    //天秤の更新処理
    balance_->Update();
    //マアトの羽
    feather_->Update();
}

void BalanceStage::Draw()
{
    //天秤の描画処理
    balance_->Draw();
    //マアトの羽の描画処理
    feather_->Draw();
}

void BalanceStage::DrawSprite()
{
}

void BalanceStage::CheckCollision(CollisionManager& collisionManager, RaySprite& raySprite)
{
    auto& colliders = balance_->GetDishColliders();

    for (int i = 0; i < colliders.size(); ++i) {
        //皿の当たり判定
        if (raySprite.Intersect(colliders[i].get())) {

            const WorldTransform* worldTransform = nullptr;

            if (i == Balance::Left) {
                worldTransform = &balance_->GetTransform(Balance::DishType::Left);
            } else {
                worldTransform = &balance_->GetTransform(Balance::DishType::Right);
            }

            if (GetItemManager()->UseItemFromSlot(
                { 0.3f,0.5f,0.25f },
                { 0.3f,0.25f,0.25f },
                "ColdHeart", worldTransform)) {

                auto coldHeart = GetItemManager()->GetItem("ColdHeart");
                auto heart = dynamic_cast<IHeart*>(coldHeart.get());
                balance_->Add(static_cast<Balance::DishType>(i), heart->GetMass());
                break;
            };

            if (GetItemManager()->UseItemFromSlot(
                { -0.3f,0.75f,0.25f },
                { -0.3f,0.5f,0.25f },
                "HeavyColdHeart", worldTransform)) {
                auto heavyColdHeart = GetItemManager()->GetItem("HeavyColdHeart");
                auto heart = dynamic_cast<IHeart*>(heavyColdHeart.get());
                balance_->Add(static_cast<Balance::DishType>(i), heart->GetMass());
                break;
            };

        }
    }


    for (auto& collider : balance_->GetDishColliders()) {
        //皿の当たり判定
        collisionManager.AddCollider(collider.get());
    }
    //天秤の当たり判定
    collisionManager.AddCollider(balance_.get());
}
