#define NOMINMAX
#include "GameScene.h"

//入力処理に必要なもの
#include "Input.h"
//Debug用のImGui表示セット

#include"DebugUI.h"
//グリッド表示
#include"DrawGrid.h"
#include "ParticleEmitter.h"
#include"Particle.h"

#include"Easing.h"
#include"SoundManager/SoundManager.h"
#include"UI/PauseScreen.h"

#include"SceneManager.h"

#include"FlagManager/FlagManager.h"

#include"../Stage/InformationStage/InformationStage.h"
#include"../Stage/MummyStage/MummyStage.h"
#include"../Stage/WaterStage/WaterStage.h"
#include"../Stage/MedjedStage/MedjedStage.h"
#include"../Stage/AmenEasyStage/AmenEasyStage.h"
#include"../Stage/AmenStage/AmenStage.h"
#include"../Stage/AnubisStage/AnubisStage.h"
#include"../Stage/MeltStage/MeltStage.h"
#include"../Stage/BastetStage/BastetStage.h"
#include"../Stage/BalanceStage/BalanceStage.h"

#include"../Stage/DebugStage/DebugStage.h"
#include"../Stage/DebugAnubisStage/DebugAnubisStage.h"

#include"ObjectManager/ObjectManager.h"
#include"RaySprite/RaySprite.h"
#include"FlagManager/FlagManager.h"
#include "ItemSlot/ItemSlot.h"


GameScene::GameScene()
{
    // 現在のカメラを設定
    currentCamera_ = camera_.get();

    //プレイヤーのインスタンスを生成
    player_ = std::make_unique<Player>();
    //レイスプライトクラス
    raySprite_ = std::make_unique<RaySprite>();

    //ライトマネージャーのインスタンスを生成
    lightingManager_ = std::make_unique<LightingManager>();
    lightingManager_->SetHandPosParent(&player_->GetEyeWorldTransform());
    lightingManager_->SetDirection(&player_->GetEyeForward());

    //衝突判定
    collisionManager_ = std::make_unique<CollisionManager>();
    //アイテム管理
    itemManager_ = std::make_unique<ItemManager>();
    itemSlot_  = std::make_unique<ItemSlot>();
    itemManager_->SetItemSlotPtr(itemSlot_.get());
    //UI管理
    uIManager_ = std::make_unique<UIManager>();
    uIManager_->SetThermographyEndFlagPtr(player_->GetIsThermographyEnd());
    //メモ管理
    memoManager_ = std::make_unique<MemoManager>();

    SetStages();

    SoundManager::SetCollisionManager(collisionManager_.get());
    SoundManager::SetRaySprite(raySprite_.get());

    //スカイボックス
    skyboxObject3d_ = std::make_unique<SkyboxObject3d>();
    skyboxObject3d_->Create();


}

void GameScene::Initialize() {

    //ライト管理の初期化
    lightingManager_->Initialize();

    //UI管理の初期化
    uIManager_->Initialize();
    //アイテム管理の初期化
    itemManager_->Init();
    //アイテムスロット
    itemSlot_->Init();
    //メモマネージャー
    memoManager_->Initialize();
    //カメラを初期化する
    camera_->Initialize();

    //ステージ遷移の初期化
    sceneChange_->Initialize();

    auto* stageManager = StageManager::GetInstance();
    //インフォメーションステージに設定する
    stageManager->SetNextStage("InformationStage", false);

#ifdef _DEVELOP
    //インフォメーションステージに設定する
    stageManager->SetNextStage("DebugAnubisStage", false);
#endif

    stageManager->Initialize();
    //現在のステージの初期化
    stageManager->TransitionStage();

    //レイスプライトクラスの初期化
    raySprite_->Initialize();

    //全ての初期化
    FlagManager::InitializeFlags();
}

void GameScene::Update() {

    //デバッグ処理
    Debug();

    lightingManager_->UpdateFlashlight();

    if (PauseScreen::GetIsBackToTitle()) {
        BackToTitle();
    }

    auto* stageManager = StageManager::GetInstance();

    if (!PauseScreen::GetIsActive() && !sceneChange_->IsStateTransition()) {
        //最初は移動しない

        bool isInformationStage = stageManager->GetCurrentStageName() == "InformationStage";
    
        //最初のステージではないならジャンプ可能
        player_->SetCanJump(!isInformationStage);
        
        //アクティブなら更新しない
        player_->Update();
        raySprite_->SetRay(Ray{ .origin = player_->GetEyeWorldPosition(),.diff = player_->GetEyeForward()});
        raySprite_->Update();

        //プレイヤーが死んだら初期化する
        if (player_->IsDead()) {
            // ステージごとの初期化
            stageManager->Reset();
        }

        if (Window::GetWindowForeGround()) {
            //WindowActiveなら
            // ItemSlotのスロット更新をかける 
            itemSlot_->Update();
        }
    }

    CameraUpdate();

    //ステージの更新処理
    stageManager->Update();

    itemManager_->Update();
    itemSlot_->ToScreen();

    if (Window::GetWindowForeGround()) {
        //WindowActiveなら
        // MemoManager
        // UIManagerを更新する
        uIManager_->UpdatePauseScreen();
        memoManager_->Update();
    }

    CheckAllCollision();

    SoundManager::Update();
}

GameScene::~GameScene()
{
    collisionManager_->Finalize();
    StageManager::GetInstance()->Finalize();
}

void GameScene::CheckAllCollision()
{

    if (PauseScreen::GetIsActive()) {
        //ポーズ中はコライダーヒットしない
        return;
    }

#ifdef _DEVELOP
    collisionManager_->UpdateAllCollider();
#endif

    //// ========================//Ray================================

    //アイテムがヒットしているか
    auto& item = itemManager_->RaycastHitItem(*raySprite_);
    if (item) { itemSlot_->OnTriggerItemPickup(item); };

    //メモがヒットしているかどうか
    memoManager_->RayCastHit(*raySprite_);
    //// ========================//Ray================================

    //コライダーの一斉クリア
    collisionManager_->ClearColliders();

    //プレイヤーのコライダーを追加する
    collisionManager_->AddCollider(player_.get());

    StageManager::GetInstance()->CheckCollision();
    //ここに入れるかどうかは迷い中
    ObjectManager::GetInstance()->CheckCollision(collisionManager_.get());

    collisionManager_->CheckAllCollisions();

}

void GameScene::BackToTitle()
{
    sceneChange_->SetState(SceneChange::kFadeIn, 1.0f);
    SceneManager::SetNextScene("Title");
}

void GameScene::SetSceneChange()
{
    sceneChange_->Initialize();
    sceneChange_->SetState(SceneChange::kFadeOut, 1.0f);
}

void GameScene::Debug()
{

    if (Input::IsTriggerKey(DIK_0)) {
       FlagManager::SetFlag("GetSolarDisc");
       //インフォメーションステージに設定する
   
       StageManager::GetInstance()->SetNextStage("BalanceStage", false);
    }

#ifdef USE_IMGUI

    ImGui::Begin("ButtobiEngine");

    if (ImGui::Button("SwitchCamera")) {
        SwitchCamera();
    };

    DebugUI::CheckFlag(isDebugCameraActive_, "isDebugCameraActive");
    //ステージの確認
    DebugUI::CheckStageManager();

    //太陽円盤取得フラグ
    bool isGetDisc = FlagManager::HasFlag("GetSolarDisc");
    ImGui::Checkbox("isGetSolarDisc", &isGetDisc);
    FlagManager::SetFlag("GetSolarDisc", isGetDisc);

    //コライダーの描画フラグ
    bool isColliderDraw =collisionManager_->GetIsDraw();
    ImGui::Checkbox("isColliderDraw", &isColliderDraw);
    collisionManager_->SetIsDraw(isColliderDraw);

    ImGui::End();
    //プレイヤーのデバッグ
    player_->Debug();

    FlagManager::DebugFlags();

#endif // !USE_IMGUI


}

void GameScene::CameraUpdate()
{

    if (isDebugCameraActive_) {
        currentCamera_->UpdateMatrix();
    } else {
        //プレイヤーの目の位置をカメラの位置とする
        camera_->SetWorldMatrix(player_->GetEyeMatrix());
        camera_->SetFovAngleY(Easing::EaseOutBack(Camera::kFovAngle, Camera::kFovAngle * 0.5f, player_->GetZoomTimer()));
        camera_->UpdateViewProjectionMatrix();
    }
}

void GameScene::SetStages()
{
    //ステージマネージャーのインスタンスを取得する
    auto* stageManager = StageManager::GetInstance();

    //プレイヤーをセットする
    stageManager->SetPlayer(player_.get());
    //メモ管理セット
    stageManager->SetMemoManager(memoManager_.get());
    //アイテム管理セット
    stageManager->SetItemManager(itemManager_.get());
    //カーソルのポジションをセットする
    stageManager->SetUIManager(uIManager_.get());
    //ライト管理をセットする
    stageManager->SetLightingManager(lightingManager_.get());
    stageManager->SetSceneChange(sceneChange_.get());
    stageManager->SetRaySprite(raySprite_.get());
    stageManager->SetCollisionManager(collisionManager_.get());

    stageManager->SetMap("InformationStage", std::move(std::make_unique<InformationStage>()));
    stageManager->SetMap("AmenEasyStage", std::move(std::make_unique<AmenEasyStage>()));
    stageManager->SetMap("AmenStage", std::move(std::make_unique<AmenStage>()));
    stageManager->SetMap("WaterStage", std::move(std::make_unique<WaterStage>()));
    stageManager->SetMap("MedjedStage", std::move(std::make_unique<MedjedStage>()));
    stageManager->SetMap("MummyStage", std::move(std::make_unique<MummyStage>()));
    stageManager->SetMap("AnubisStage", std::move(std::make_unique<AnubisStage>()));
    stageManager->SetMap("MeltStage", std::move(std::make_unique<MeltStage>()));
    stageManager->SetMap("BastetStage", std::move(std::make_unique<BastetStage>()));
    stageManager->SetMap("BalanceStage", std::move(std::make_unique<BalanceStage>()));

    stageManager->SetMap("DebugStage", std::move(std::make_unique<DebugStage>()));
    stageManager->SetMap("DebugAnnubisStage", std::move(std::make_unique<DebugAnubisStage>()));

}

void GameScene::DrawModel() {

#ifdef _DEVELOP
    DrawGrid::Draw();
#endif

    skyboxObject3d_->Draw(*currentCamera_);
    memoManager_->Draw();
    itemManager_->Draw(*currentCamera_);

    //ステージごとの描画
    StageManager::GetInstance()->DrawModel();

    //プレイヤーの描画
    player_->Draw();



#ifdef _DEVELOP
    collisionManager_->DrawAllCollider();
#endif
}

void GameScene::DrawSprite() {
    

    Sprite::PreDraw();
    itemSlot_->DrawUI();
    uIManager_->DrawPauseScreen();
    //ステージごとのスプライトを描画する
    StageManager::GetInstance()->DrawSprite();

    memoManager_->DrawUI();
    uIManager_->DrawCurPos();
    //レイスプライトの描画
    raySprite_->Draw();
    uIManager_->DrawEffect();
    sceneChange_->Draw();

}

void GameScene::Draw3DUI()
{    
    //アイテムを手前に描画する
    itemSlot_->Draw();

}
