#include "MedjedStage.h"
#include"SoundManager/SoundManager.h"
#include"Sound.h"
#include "ParticleEmitter.h"
#include"../StageManager/StageManager.h"
#include"DebugUI.h"
#include"SoundFactory.h"


const bool MedjedStage::IsClear()
{
    //メジェド様が死亡
    return  medjedManager_->GetIsEnemyDead();
}

MedjedStage::MedjedStage()
{
    backGround_ = std::make_unique<BackGround>();
    medjedManager_ = std::make_unique<MedjedManager>();
    auto player = GetPlayer();
    medjedManager_->SetTargetPos(&player->GetEyeWorldPosition());
    auto* enemy = medjedManager_->GetEnemy();
    rhythmBullet_ = std::make_unique<RhythmBullet>(enemy, player);
    //パーティクルの作成
    CreateParticle();
    //HPゲージの追加
    GetUIManager()->CreateHpGage(*medjedManager_->GetEnemyHPsPtr(), *player->GetHpsPtr());
}

void MedjedStage::Initialize()
{

}

void MedjedStage::StageTransitionInitialize()
{

    Sound::PlaySE(SoundFactory::VOICE_Asobimasyo, 0.5f);

    //ステージのロード
    LoadAndCreateObject("MedjedStage_objectEditor");

    backGround_->Initialize();
    backGround_->Update();


    medjedManager_->Initialize();

    rhythmBullet_->Initialize();


    //パーティクルの初期化
    particleEmitters_[kMedjed_Particle]->GetEmitter().transform.Parent(medjedManager_->GetMedjedWorldTransform());

    //メモの生成
    GetMemoManager()->GenerateMemos({ MemoManager::BOOK3});
    //アイテムの生成
    GetItemManager()->GenerateItems({"SunRod"});

    GetPlayer()->Init({0.0f, 0.0f, 0.0f});
}

void MedjedStage::Update()
{

    medjedManager_->Update();
    backGround_->Update();

    //メジェド様が出現したかどうかで音を区別する
    SoundManager::SetMedjedApper(FindMedjed() && medjedManager_->GetIsApperMedjed());

    if (FindMedjed()) {

        backGround_->UpdateApperMedjed();

        if (medjedManager_->GetIsApperMedjed()) {
            //メジェド出現！
            if (rhythmBullet_) {
                rhythmBullet_->SetSound(SoundFactory::BGM_ArabRuins);
                rhythmBullet_->Update();
            }


        }


        //ライト管理
        GetLightManager()->UpdateDirectionalLight();

        if (GetEnemyApper()) {
            particleEmitters_[kSky_Particle]->GetEmitter().transform.Parent(medjedManager_->GetEnemyWorldTransform());
            UpdateEmitter(kSky_Particle);
        }


        auto enemyPhase = medjedManager_->GetEnemyState();

        //透明移動じゃないときEmitする
        if (enemyPhase != IEnemy::STATE::ALPHA_WALK && enemyPhase != IEnemy::STATE::BEAM) {
            UpdateEmitter(kMedjed_Particle);
        }


        GetUIManager()->UpdateGage();

    }

    if (IsClear()) {
        //クリアしたらシーンを切り替える
        TransitionScene();
    }

#ifdef USE_IMGUI

    DebugUI::CheckEmitter(particleEmitters_[kSky_Particle]->GetEmitter());
    DebugUI::CheckEmitter(particleEmitters_[kMedjed_Particle]->GetEmitter());

#endif // !USE_IMGUI

}

void MedjedStage::Draw()
{
    backGround_->Draw();

    if (FindMedjed()) {
        backGround_->DrawField();
    }

    medjedManager_->Draw();

    if (FindMedjed()) {
        if (rhythmBullet_) {
            rhythmBullet_->Draw();
        }

    }

}

void MedjedStage::DrawSprite()
{
    if (FindMedjed()) {
        //HPゲージ描画
        GetUIManager()->DrawHPGauge();
    }
}

void MedjedStage::CheckCollision(CollisionManager& collisionManager, RaySprite& raySprite)
{
    //メジェドたちがヒットしているかどうか
    medjedManager_->RayCastHit(raySprite);
    //弾がヒットしているかどうか
    if (rhythmBullet_) {
        rhythmBullet_->GetShotBulletManager()->RayCastHit(raySprite);
        rhythmBullet_->GetShotBeamManager()->RayCastHit(raySprite);
    }

    //メジェド探したかどうか
    if (FindMedjed()) {

        collisionManager.AddCollider(medjedManager_->GetMedjed());

        if (medjedManager_->GetIsApperMedjed()) {

            auto* enemy = medjedManager_->GetEnemy();

            collisionManager.AddCollider(enemy);

            for ( auto& [name, group] : enemy->GetColliderGroup()) {
                //各コライダーの登録
                collisionManager.AddCollider(group.collider_.get());
            }

            //巨大メジェド出現し、弾を打ってくる
            for (auto& bullet : rhythmBullet_->GetBullet()) {
                if (bullet->GetIsActive()) {
                    collisionManager.AddCollider(bullet.get());
                }
            }

        }
        //medjedが床と判定するから
        collisionManager.AddCollider(backGround_->GetBuilding()->GetFloor().get());

    } else {
        for (auto& medjed : medjedManager_->GetAllMedjeds()) {
            collisionManager.AddCollider(medjed.get());
        }

    }

    // 壁との当たり判定
    for (auto& [type, object] : backGround_->GetBuilding()->GetWalls()) {
        collisionManager.AddCollider(object.get());
    }

}

void MedjedStage::UpdateEmitter(const Particles& particles)
{
    particleEmitters_[particles]->Update();
}

void MedjedStage::CreateParticle()
{
    for (int i = 0; i < particleEmitters_.size(); ++i) {
        particleEmitters_[i] = std::make_unique<ParticleEmitter>();
        particleEmitters_[i]->Initialize();
    }

    particleEmitters_[kMedjed_Particle]->SetName("medjedParticle");
    particleEmitters_[kSky_Particle]->SetName("people");

    auto& emitter0 = particleEmitters_[kMedjed_Particle]->GetEmitter();
    emitter0.count = 8;
    emitter0.startColor = { 1.0f,0.75f,0.75f,1.0f };
    emitter0.endColor = { 1.0f,0.75f,0.75f,0.0f };
    emitter0.frequencyTime = 0.25f;
    emitter0.lifeTime = 6.0f;
    emitter0.blendMode = kBlendModeMultiply;
    emitter0.movement = ParticleMovements::kParticleSphere;
    emitter0.radius = 3.0f;
    float pi = Math::kPi;
    emitter0.rotateAABB_ = { .min = {-pi ,-pi ,-pi } ,.max = { pi, pi, pi} };
    emitter0.isLoop_ = true;
    emitter0.accelerationField_.acceleration.y = 5.0f;
    emitter0.accelerationField_.area = { .min = {-25.0f,0.0f,-25.0f},.max = {25.0f,40.0f,25.0f} };

    auto& emitter1 = particleEmitters_[kSky_Particle]->GetEmitter();
    emitter1.transform.eTransform_.translate.y = 30.0f;
    emitter1.transform.eTransform_.scale = { 10.0f,10.0f,10.0f };
    emitter1.count = 4;
    emitter1.startColor = { 1.0f,0.75f,0.75f,1.0f };
    emitter1.endColor = { 1.0f,0.75f,0.75f,0.0f };
    emitter1.frequencyTime = 0.1f;
    emitter1.lifeTime = 10.0f;
    emitter1.blendMode = kBlendModeScreen;
    emitter1.velocityAABB = { { -10.0f,-10.0f,-10.0f }, { 10.0f,0.0f,10.0f } };
    emitter1.rotateAABB_ = { .min = {-pi ,-pi ,-pi } ,.max = { pi, pi, pi} };
    emitter1.isLoop_ = true;
    emitter1.accelerationField_.acceleration.y = 10.0f;
    emitter1.accelerationField_.area = { .min = {-25.0f,0.0f,-25.0f},.max = {25.0f,15.0f,25.0f} };
}

void MedjedStage::TransitionScene()
{
    //メジェドを倒したらシーン切り替え
    StageManager::GetInstance()->TransitionScene("Result");
}
