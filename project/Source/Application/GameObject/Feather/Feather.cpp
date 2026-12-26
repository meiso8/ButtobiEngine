#include "Feather.h"
#include"ModelManager.h"
#include"Model.h"
#include"Object3d.h"

Feather::Feather()
{
    object_ = std::make_unique<Object3d>();
    object_->Create();
    Model* model = ModelManager::LoadModelAndGet("Resource/Models/Feather/Feather.obj");
    object_->SetMeshAndMaterial(model);
    object_->SetTemperature(0.1f);
}

Feather::~Feather()
{
    object_->GetWorldTransform().parent_ = nullptr;
}

void Feather::Initialize()
{
    object_->Initialize();
    object_->SetTranslate({ 0.0f,0.82f,0.0f });
}

void Feather::Update()
{
    object_->Update();
}

void Feather::Draw()
{
    object_->Draw();
}

void Feather::SetParent(const WorldTransform& parent)
{
    object_->GetWorldTransform().Parent(parent);
}
