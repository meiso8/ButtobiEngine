#pragma once
#include"Object3d.h"
#include"Quaternion/Quaternion.h"
#include"Animation/Animation.h"
#include<memory>
#include"Bone.h"
#include"SkinningModel.h"


struct SkinCluster;

struct ModelData;
class CommandList;

class AnimationObject3d :public Object3d
{
public:
    AnimationObject3d();
    ~AnimationObject3d();
    void Initialize()override;
    void SetModelAndLoadAnimation(const Model* model);

    //オーバーライド
    void Update()override;
    void OnlyWorldTransformUpdate();
    void UpdateAniTimer(const bool& isLoop = true);
    bool IsAnimEnd();
    void Draw(const BlendMode& blendMode = kBlendModeNormal, 
        const CullMode& cullMode = kCullModeBack,
        const MaskMode maskMode = kAll,
        const bool usePSOKey =false, 
        const TextureFactory::Handle skyBoxTexture = TextureFactory::Handle::SKYBOX_TEX,
        const TextureFactory::Handle dissolveTexture = TextureFactory::Handle::NOISE0,
        const bool useObjectManagerDraw = true
    )override;
    void DrawCommand(Camera& camera)override;
    /// @brief メッシュデータのドロー
    /// @param commandList コマンドリストをセットする
    void MeshDraw()override;
    void SetSkinning(const bool& flag) { isSkinning_ = flag; }
    void SetAnimation(const std::string animName,const float& blendTime = 0.25f);
    const std::string GetCurrentAnimation() { return currentAnimation_; }
   const std::map<std::string, Animation>& GetAnimations()const;
    Matrix4x4 GetWorldJointMatrix(const std::string name);
    const float GetCurrentAnimProgress();

    void ImGuiDebugBone();

private:

    void UpdateAnimation();
    const Animation* FindAndGetAnimation();
private:

    float animationTime_ = 0.0f;

    std::vector<Joint> preJoints_;
    std::vector<Joint> nextJoints_;
    float blendTimer_ = 0.0f;
    float blendTime_ = 0.25f;
    bool isBlendEnd_ = false;

    std::string currentAnimation_ = "";

    Matrix4x4 worldMatrix_ = { 0.0f };
    bool isSkinning_ = true;
    //ここで作成中
    std::unique_ptr<SkinningModel> skinningModel_ = nullptr;
#ifdef _DEBUG
    //ここで作成中
    std::unique_ptr< DebugBone> debugBone_ = nullptr;
#endif
};

