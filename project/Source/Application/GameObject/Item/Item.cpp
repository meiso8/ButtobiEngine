#include"Item.h"
#include"Model.h"
#include"TransformAni/TransformAni.h"
#include"TimeManager.h"
#include"MakeMatrix.h"
#include"../StageManager/StageManager.h"

#include"CoordinateTransform.h"

namespace {

    constexpr float kGetAniRotateTime = 2.1f;
    constexpr float kGetAniLerpScreenTime = 2.0f;
}

Item::Item()
{
    object_ = std::make_shared<Object3d>();
    object_->Create();
    object_->SetUseOutLine(true);

    SetAABB({ .min = { -0.25f,-0.25f,-0.25f },.max = { 0.25f,0.25f,0.25f } });
    SetCollisionAttribute(CollisionTag::GetTag("Item"));
    SetCollisionMask(!CollisionTag::GetTag("Item"));
    SetWorldMatrix(*object_);

}
Item::~Item()
{
    object_->UnRegisterObject();
}

void Item::Init()
{
    InitFlagsAndAniTimer();
    object_->Initialize();
    SetParent(nullptr);
    InitStartAndEndPos();
}

void Item::Draw(const bool useItemCamera, Camera& camera)
{
    object_->Draw(kBlendModeNormal, kCullModeBack, kAll, false, TextureFactory::SKYBOX_TEX, TextureFactory::NOISE0, !useItemCamera);

    if (useItemCamera) {
        object_->DrawCommand(camera);
    }

}

void Item::OnCollision(Collider* collider)
{
    //Useしていないときまたはゲットしてないときにアウトラインを出す設定をする
    object_->SetUseOutLine(!isGet_ || !isUsed_);

    OnCollisionCollider();
}

void Item::GetAnimRotate()
{
    TransformAni::RotateY(object_->GetWorldTransform(), 1.0f, getAnimRotateX_);
}

void Item::SettingForGetAnimation()
{
    object_->Initialize();
    //一度親子関係を消す
    SetParent(nullptr);
    startPos_ = { 0.0f,0.0f,1.0f };
    object_->SetTranslate(startPos_);
    object_->Update();
    isGet_ = true;
}

void Item::UpdateAniTimer(const float& endTime)
{
    if (aniTimer_ == endTime) {
        //アニメーションが終わりまで行ったら終了フラグを立てる。
        isAnimEnd_ = true;
        return;
    }

    aniTimer_ += TimeManager::DeltaTime();
    aniTimer_ = std::clamp(aniTimer_, 0.0f, endTime);
}

void Item::InitFlagsAndAniTimer()
{

    InitAniTimerAndAnimEndFlag();
    //使用フラグ
    isUsed_ = false;
    //取得する
    isGet_ = false;
    //溶け終わり
    isMelt_ = false;
}

void Item::InitStartAndEndPos()
{
    startPos_ = { 0.0f };
    endPos_ = { 0.0f };
}

void Item::InitAniTimerAndAnimEndFlag()
{
    //アニメーションタイマーを0に初期化
    aniTimer_ = 0.0f;
    //アニメーション終了フラグ
    isAnimEnd_ = false;
}

void Item::SetObj(
    const std::string& modelName,
    const std::string& itemName,
    const std::string& description,
    const std::string& useStage,
    const float temperature,
    Object3d::LightMode lightMode,
    const float environmentCoefficient,
    const float screenEndSize,
    const float getAnimRotateX
)
{
    name_ = itemName;
    useStage_ = useStage;
    description_ = description;
    screenEndSize_ = screenEndSize;
    getAnimRotateX_ = getAnimRotateX;

    object_->SetMeshAndMaterial(ModelManager::GetModel(modelName));
    object_->SetTemperature(temperature);
    object_->SetLightMode(lightMode);
    object_->SetEnvironmentCoefficient(environmentCoefficient);

    object_->SetObjectName(name_);
    object_->RegisterObject();
}


void Item::UpdateGetAnimation(const Vector2& screenPos, const Matrix4x4& matInverseVPV)
{

    UpdateAniTimer();

    if (aniTimer_ <= kGetAniRotateTime) {
        GetAnimRotate();
    }
    if (aniTimer_ > kGetAniLerpScreenTime) {
        LerpScreenPosAndScale(screenPos, matInverseVPV);
    }
}

const uint32_t Item::GetObjectID()
{
    if (object_) {
        return object_->GetObjectID();
    }

    return 0;

}

void Item::SetMeltData(const float temperature, const float size, const float time, const float thickness)
{
    object_->SetTemperature(temperature);
    object_->SetMeltDataSize(size);
    object_->SetMeltDataTime(time);
    object_->SetMeltDataThickness(thickness);
}


void Item::UpdateMelt(const float maxMeltTime)
{   
    //溶ける
    float meltTime = object_->GetMeltData().time;

    meltTime += TimeManager::DeltaTime();

    meltTime = std::clamp(meltTime, 0.0f, maxMeltTime);
    object_->SetMeltDataTime(meltTime);

    if (meltTime >= 7.5f) {
        isMelt_ = true;
    }

    float time = meltTime / maxMeltTime;
    time = std::min(time, 1.0f);

    //温度の設定
    object_->SetTemperature(time);
}

void Item::SetGlass(const float refraction,const float glassFactor)
{
    object_->SetRefraction(refraction);
    object_->SetGlassFactor(glassFactor);
}

void Item::BaseUse()
{    
    //オブジェクトのスケールを設定
    object_->SetScale(Math::UNIT_SCALE);
    //アニメーション
    InitAniTimerAndAnimEndFlag();
    isUsed_ = true;
    isGet_ = false;
}

bool Item::IsUseStage()
{
    return (useStage_ == StageManager::GetInstance()->GetCurrentStageName());
}

void Item::LerpScreenPosAndScale(const Vector2& screenPos, const Matrix4x4& matInverseVPV)
{

    float localTime = (aniTimer_ - 2.0f) / 2.0f;
    // スクリーン座標 → ワールド座標に変換（Z=0.5f くらいがちょうど中間）
    Vector3 screenPoint = { screenPos.x, screenPos.y, 0.0f };
    Vector3 worldPos = CoordinateTransform(screenPoint, matInverseVPV);

    // アイテムの位置を更新！ Trigger時に格納したstartPos
    object_->SetTranslate(Lerp(startPos_, worldPos, localTime));
    //スケールのラープ
    object_->SetScale(Lerp(Math::UNIT_SCALE, Vector3{ screenEndSize_,screenEndSize_,screenEndSize_ }, localTime));
}

void Item::SetStartEndPos(const Vector3& start, const Vector3& end)
{
    startPos_ = start;
    endPos_ = end;
}

void Item::Update()
{
    object_->Update();
}