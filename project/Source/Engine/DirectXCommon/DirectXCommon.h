#pragma once

#include"DXGIFactory.h"
#include"GPU.h"
#include"SwapChain.h"
#include"DebugError.h"

#include"RenderTargetView.h"

#include"PSO/Depth.h"//StencilTextureの作成関数　奥行き
#include"CompileShader/CompileShader.h"

#include"Window.h"
#include<array>
#include"ImGuiClass.h"

#include <memory>

#include"PostEffectMaterial/PostEffectMaterial.h"
//Textureデータを読み込むためにDirectXTex.hをインクルード
#include"../externals/DirectXTex/DirectXTex.h"

#include"Vector4.h"
#include"../RenderTexture/RenderTexture.h"
#include"TransitionBarrier.h"
#include"Device/Device.h"

struct TextureResource;
class DepthTexture;
class CbvSrvUavDescriptorHeap;
class RtvDescriptorHeap;
class DsvDescriptorHeap;
class CommandListManager;

class DirectXCommon
{


private:
    std::unique_ptr<Device>device_ = nullptr;
    DXGIFactory dxgiFactory_ = {};

    GPU gpu_ = {};
    DebugError debugError_ = {};

    std::unique_ptr<RenderTexture> renderTexture_ = nullptr;
    std::unique_ptr<RenderTexture> renderTextureForSprite_ = nullptr;
    TransitionBarrier barrierMain_;
    TransitionBarrier barrierLoad_;
public:
    RenderTexture* GetRenderTexture() { return renderTexture_.get(); };
    void Finalize();
    ~DirectXCommon();
    
    /// @brief 初期化
    /// @param window windowクラスを渡す
    void InitializeDevice();
    void InitializeBarrier(CommandListManager& commandListManager);

    /// @brief 描画前処理
    /// @param color 画面の色を指定する
    void RenderTexturePreDraw(CommandListManager& commandListManager, DsvDescriptorHeap* dsvDescriptorHeap, DepthTexture* depthTexture);
    void SettingDepthBarrier(DepthTexture* depthTexture,const bool toWrite);
    void PrepareDepthFor3DUI(SwapChain& swapChainClass, CommandListManager& commandListManager, DsvDescriptorHeap* dsvDescriptorHeap, DepthTexture* depthTexture);
    void PostCommandFor3DUI(SwapChain& swapChainClass, RtvDescriptorHeap* rtvDescriptorHeap);
    void DrawRenderTexture(SwapChain& swapChainClass,RtvDescriptorHeap* rtvDescriptorHeap);

    void RenderTexturePostDraw(DepthTexture* depthTexture);

    void SettingIdTextureBarrierPre();
    void SettingIdTextureBarrierPost();

    void SettingObjectIdTextureBarrier(D3D12_RESOURCE_STATES stateBefore, D3D12_RESOURCE_STATES stateAfter);

    /// @brief 描画前処理
    void PreDraw(SwapChain& swapChainClass,CommandListManager& commandListManager);

    void RenderTextureForSpritePreDraw(CommandListManager& commandListManager);
    void RenderTextureForSpritePostDraw();

    void InitializeRenderTexture(CommandListManager& commandListManager,RtvDescriptorHeap* rtvDescriptorHeap, CbvSrvUavDescriptorHeap* srvDescriptorHeap);

    void UpdateRenderTexture(CbvSrvUavDescriptorHeap* srvDescriptorHeap);
    DXGIFactory& GetDXGIFactory() { return dxgiFactory_; };
    TransitionBarrier& GetMainBarrier() { return barrierMain_; };
    Device* GetDeviceClass() { return device_.get(); }
};

