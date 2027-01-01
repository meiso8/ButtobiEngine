#include "HeavyColdHeart.h"

void HeavyColdHeart::Init()
{
    Item::Init();
    SetTranslate({ -1.0f,1.0f,10.0f });
    SetScale({ size_,size_,size_ });
}
