#pragma once
#include"WorldTransform.h"
#include"Vector3.h"

class TransformAni
{
public:
    /// @brief Y軸に回転
    /// @param worldTransform　ワールドトランスフォーム 
    /// @param rotateSpeed 回転速度
    /// @param constRotateX rotateXの一定の値
    static void RotateY(WorldTransform& worldTransform, const float& rotateSpeed, const float constRotateX);
    static void PoyoPoyo(WorldTransform& worldTransform, const float& timer, const float& defaultScale);
    static void PoyoPoyo(Vector2& size, const float& timer, const float& defaultScale,const float& amplitude);
    static void LookTarget(WorldTransform& worldTransform, const Vector3& target);
};