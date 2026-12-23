#include "InformationRoom.h"
#include"ModelManager/ModelManager.h"
#include"Model.h"
InformationRoom::InformationRoom() {
    model_ = ModelManager::LoadModelAndGet("Resource/Models/Information/information.obj");
    buildingPos_->SetMeshAndMaterial(model_);
    buildingPos_->SetLightMode(Object3d::LightMode::kLightModeHalfL);
};

void InformationRoom::Draw() {
    buildingPos_->Draw();
}
void InformationRoom::SetWallPos() {

    constexpr float halfWidth = 4.0f;
    constexpr float halfDepth = 4.0f;
    constexpr float wallThickness = 1.0f;
    constexpr float halfWall = wallThickness * 0.5f;

    walls_[Wall0]->SetPos({ 0.0f, 0.0f, -halfDepth }); // 奥
    walls_[Wall1]->SetPos({ 0.0f, 0.0f,  halfDepth }); // 手前
    walls_[Wall2]->SetPos({ -halfWidth, 0.0f, 0.0f }); // 左
    walls_[Wall3]->SetPos({ halfWidth, 0.0f, 0.0f }); // 右

};
void InformationRoom::SetWallAABB() {
    AABB wallLongX = {
    { -4.0f, 0.0f, -0.5f },
    {  4.0f, 16.5f, 0.5f }
    };

    AABB wallLongZ = {
        { -0.5f, 0.0f, -4.0f },
        {  0.5f, 16.5f, 4.0f }
    };

    aabbs_[Wall0] = wallLongX;
    aabbs_[Wall1] = wallLongX;
    aabbs_[Wall2] = wallLongZ;
    aabbs_[Wall3] = wallLongZ;

    for (const auto& [type, pos] : walls_) {
        pos->SettingAABB(aabbs_[type]);
    }
};