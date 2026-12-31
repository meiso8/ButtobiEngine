#include "Ticket.h"
#include"Object3d.h"
#include"Easing.h"
#include"TimeManager.h"

void Ticket::Init()
{
    Item::Init();

    generateAnimationTimer_ = 0.0f;

    SetRotate({ Math::kPi,-Math::kHPi,0.0f });
}

void Ticket::Update()
{
    if (!IsGet()) {
        //未取得時
        if (generateAnimationTimer_ < 2.0f) {
            generateAnimationTimer_ += TimeManager::DeltaTime();
            const auto& [start, end] = GetStartEndPos();
            Vector3 position = Easing::EaseOutBack(start, end, TimeManager::GetLocalTimer(generateAnimationTimer_, 0.0f, 2.0f));
            SetTranslate(position);
    
        }
    }

    Item::Update();
}
