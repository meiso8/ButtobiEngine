#include "Building.h"
#include "Model.h"
#include "Camera.h"
#include "Input.h"
#include "Texture.h"
#include"CollisionConfig.h"
#include"AABB.h"
#include"TimeManager.h"
Building::Building() {

    model_ = ModelManager::GetModel("mummyRoom.obj");

    buildingPos_ = std::make_unique<Object3d>();
    buildingPos_->Create();
    buildingPos_->SetMeshAndMaterial(model_);
    buildingPos_->SetLightMode(Object3d::LightMode::kLightModeNone);

    walls_[Wall0] = std::make_unique<FieldCollider>();
    walls_[Wall1] = std::make_unique<FieldCollider>();
    walls_[Wall2] = std::make_unique<FieldCollider>();
    walls_[Wall3] = std::make_unique<FieldCollider>();


    for (const auto& [type, object] : walls_) {
        object->SetTexture(TextureFactory::TEST3);
        object->SetTemperature(0.1f);
    }

    //地面だけ別枠にしておく
    floor_ = std::make_unique<FieldCollider>();
    floor_->SetCollisionAttribute(CollisionTag::GetTag("Floor")| CollisionTag::GetTag("Wall"));
    floor_->SetTexture(TextureFactory::WHITE_1X1);
    floor_->SetTemperature(0.2f);

}

Building::~Building()
{
    walls_.clear();
}

void Building::Init()
{
    buildingPos_->Initialize();

    for (const auto& [type, pos] : walls_) {
        pos->Initialize();
    }

    SetWallAABB();

    SetWallPos();
    //床の色をグレーにする
    floor_->SetColor({ 0.0625f,0.0625f,0.0625f,1.0f });

}

void Building::SetWallAABB()
{
    // 奥の壁
    aabbs_[Wall0] = {
        { -kWallWidth_,kWallMinHeight_, -kWallThickness_ },
        { kWallWidth_, kWallMaxHeight_, kWallThickness_ }
    };

    // 手前の壁
    aabbs_[Wall1] = aabbs_[Wall0];

    // 左の壁
    aabbs_[Wall2] = {
        { -kWallThickness_,kWallMinHeight_,-kWallWidth_ },
        { kWallThickness_,kWallMaxHeight_, kWallWidth_ }
    };

    // 右の壁
    aabbs_[Wall3] = aabbs_[Wall2];

    // 床
    AABB floorAABB = {
           { -kWallWidth_, -kFloorThickness_, -kWallWidth_ },
        { kWallWidth_, kFloorThickness_,  kWallWidth_ }
    };

    floor_->SettingAABB(floorAABB);

    for (const auto& [type, pos] : walls_) {
        pos->SettingAABB(aabbs_[type]);
    }
}

void Building::SetWallPos()
{
    // 前後左右の壁と床の位置を設定
    walls_[Wall0]->SetPos({ kWallOriginPos_,kWallOriginPos_, -kWallPosXZ_ }); // 奥の壁
    walls_[Wall1]->SetPos({ kWallOriginPos_, kWallOriginPos_, kWallPosXZ_ }); // 手前の壁
    walls_[Wall2]->SetPos({ -kWallPosXZ_,kWallOriginPos_, kWallOriginPos_ }); // 左の壁
    walls_[Wall3]->SetPos({ kWallPosXZ_,kWallOriginPos_, kWallOriginPos_ });  // 右の壁
    floor_->SetPos({ kWallOriginPos_, kFloorPosY_, kWallOriginPos_ });  // 床

}

void Building::Update()
{
    for (const auto& [type, pos] : walls_) {
        pos->Update();
    }

    floor_->Update();
}

void Building::Draw()
{
    for (const auto& [type, pos] : walls_) {
        pos->Draw();
    }

    floor_->Draw();
}

FieldCollider::FieldCollider()
{
    cube_ = std::make_unique<Primitive>();
    cube_->Create(PrimitiveGenerator::CreateCube());

    object_ = std::make_unique<Object3d>();

    object_->Create();
    object_->SetMeshAndMaterial(cube_.get());

    SetCollisionAttribute(CollisionTag::GetTag("Wall"));
    SetCollisionMask(
        CollisionTag::GetTag("Player")
        | CollisionTag::GetTag("Enemy")
    );
    SetWorldMatrix(object_->GetWorldTransform());
}

void FieldCollider::Update()
{

    object_->Update();

}

void FieldCollider::Draw()
{
    object_->Draw();
}

void FieldCollider::Initialize()
{
    object_->Initialize();
    object_->SetUVScale({ 4.0f,1.0f,1.0f });
}

void FieldCollider::OnCollision(Collider* collider)
{

}

void FieldCollider::SettingAABB(const AABB& aabb)
{
    SetAABB(aabb);
    object_->SetScale(aabb.max - aabb.min);
}

void FieldCollider::SetPos(const Vector3& pos)
{
    object_->SetTranslate(pos);
}
