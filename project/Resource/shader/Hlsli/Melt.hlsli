#ifndef MELT_FUNCTIONS_HLSLI
#define MELT_FUNCTIONS_HLSLI
#include"BalloonData.hlsli"
#include"WaveData.hlsli"

struct Melt
{
    float time;
    float size;
    float meltTime;
    float thickness;
    
    float endPos;
    float padding[3];
};

float4 MeltStart(float4 position, float3 normal, float thickness,float endPos, float size, float melt)
{

    bool isMelting = melt >= 0.5f;
    float meltTimer = lerp(0, clamp((melt - 0.5f) * 2.0f, 0.0f, 1.0f), isMelting);

    // Horizontal
    position.xz += normal.xz * melt * lerp(1.0f, size, meltTimer);
    // To Sphere
    position = SphereUpdate(position, size, meltTimer);
    // 
    position.y = lerp(position.y, endPos, melt);
    // Vertical InitPosY To Size 
    position.y += normal.y * thickness * lerp(1.0f, size, meltTimer);
    return position;
}

float4 MeltUpdate(float3 normal, float4 position, Melt melt)
{
    // MeltTime
    melt.time = min(melt.time, melt.meltTime * 3.0f - melt.thickness);
    
    //for Half Up Position
    if (position.y >= 0.5f)
    {
        position.y += WaveCreate(position, float3(0.0f, 1.0f, 0.0f), melt.time, melt.thickness * melt.time * 0.25f, 20);
        
    }
    //MeltTimerCul
    float meltTimer = clamp((melt.time - melt.meltTime) * rcp(melt.meltTime * 2.0f), 0.0f, 1.0f);
    //MeltStartFlag
    bool isMeltStart = melt.time >= melt.meltTime;
    
    return lerp(position, MeltStart(position, normal, melt.thickness, melt.endPos,melt.size, meltTimer), lerp(0, meltTimer, isMeltStart));

}

#endif // MELT_FUNCTIONS_HLSLI