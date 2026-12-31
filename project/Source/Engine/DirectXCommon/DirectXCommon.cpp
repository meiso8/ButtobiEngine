#include "DirectXCommon.h"
#include"Log.h"

#include<cassert>

#include"CbvSrvUavDescriptorHeap.h"
#include"RtvDescriptorHeap.h"
#include"DsvDescriptorHeap.h"

#include "PostProcessManager/PostProcessManager.h"

#include"DebugUI.h"
#include"Input.h"
#include"ResourceManager/ResourceManager.h"
#include"DepthTexture/DepthTexture.h"
#include"../CommandListManager/CommandListManager.h"

using namespace Microsoft::WRL;

DirectXCommon::~DirectXCommon()
{

    renderTexture_->Clear();
    renderTextureForSprite_->Clear();
 
}

void DirectXCommon::Finalize()
{
    LogFile::Log("DirectXCommon Finalize\n");
}

void DirectXCommon::InitializeBarrier(CommandListManager& commandListManager)
{    //コマンドリストのセット
    barrierMain_.SetCommandList(commandListManager.GetCommandList(CommandListManager::kMain));
    barrierLoad_.SetCommandList(commandListManager.GetCommandList(CommandListManager::kLoad));
}

void DirectXCommon::RenderTexturePreDraw(CommandListManager& commandListManager,DsvDescriptorHeap* dsvDescriptorHeap, DepthTexture* depthTexture)
{

    auto* commandList = commandListManager.GetCommandList(CommandListManager::kMain);

    SettingDepthBarrier(depthTexture, true);

    auto& renderTextureDataNormal = renderTexture_->GetRenderTextureData(RenderTexture::kNormal0);
    auto& renderTextureDataThermography = renderTexture_->GetRenderTextureData(RenderTexture::kThermography);
    auto& renderTextureDataID = renderTexture_->GetRenderTextureData(RenderTexture::kObjectID);

    // 3つのレンダーターゲットハンドルを入れる配列を用意
    D3D12_CPU_DESCRIPTOR_HANDLE rtvHandles[3];

    // SV_TARGET0 用 (メインカラー)

    rtvHandles[0] = renderTextureDataNormal.resource.rtvHandleCPU;
    // SV_TARGET1 用 (温度バッファ) 
    rtvHandles[1] = renderTextureDataThermography.resource.rtvHandleCPU;
    //SV_TARGET2 用 (IDバッファ)
    rtvHandles[2] = renderTextureDataID.resource.rtvHandleCPU;

    //TransitionBarrierの設定
    barrierMain_.SettingBarrierSRVforRTV(renderTextureDataNormal.resource.Get());
    barrierMain_.SettingBarrierSRVforRTV(renderTextureDataThermography.resource.Get());
    barrierMain_.SettingBarrierSRVforRTV(renderTextureDataID.resource.Get());

    //描画用のRTVとDSVを設定する 
    D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle = dsvDescriptorHeap->GetDescriptorHeap()->GetCPUDescriptorHandleForHeapStart();
    // 第1引数を 3 に変更して3つのRTVを同時にバインド
    commandList->OMSetRenderTargets(3, rtvHandles, false, &dsvHandle);

    //指定した色で画面全体をクリアする
    Vector4 color = renderTexture_->GetColor();
    float clearColor[] = { color.x,color.y,color.z,color.w };//青っぽい色。RGBAの順
    commandList->ClearRenderTargetView(renderTextureDataNormal.resource.rtvHandleCPU, clearColor, 0, nullptr);

    //指定した深度で画面全体をクリアする
    commandList->ClearDepthStencilView(dsvHandle, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);

    //温度バッファ(Index 1)のクリア処理を追加
    D3D12_CPU_DESCRIPTOR_HANDLE rtvTemp = renderTexture_->GetRenderTextureData(RenderTexture::kThermography).resource.rtvHandleCPU;
    commandList->ClearRenderTargetView(rtvTemp, clearColor, 0, nullptr);

    // IDバッファ(Index 2)のクリア処理
    commandList->ClearRenderTargetView(renderTextureDataID.resource.rtvHandleCPU, clearColor, 0, nullptr);
   
    auto* ppm = PostProcessManager::GetInstance();

    PostProcessManager::Layer modelLayer = PostProcessManager::kModel;
    ppm->ClearEffects(modelLayer);
}


void DirectXCommon::SettingDepthBarrier(DepthTexture* depthTexture,const bool toWrite)
{
    if (toWrite) {
        barrierMain_.SettingBarrier(
            depthTexture->GetResource(),
            D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
            D3D12_RESOURCE_STATE_DEPTH_WRITE);

    } else {
        barrierMain_.SettingBarrier(
            depthTexture->GetResource(),
            D3D12_RESOURCE_STATE_DEPTH_WRITE,
            D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    }

}

void DirectXCommon::PrepareDepthFor3DUI(SwapChain& swapChainClass, CommandListManager& commandListManager, DsvDescriptorHeap* dsvDescriptorHeap, DepthTexture* depthTexture)
{
    auto* commanList = commandListManager.GetCommandList(CommandListManager::kMain);

    SettingDepthBarrier(depthTexture, true);

    // SV_TARGET0 用 (メインカラー)
    auto rtvHandle = swapChainClass.GetHandle();

    //描画用のRTVとDSVを設定する 
    D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle = dsvDescriptorHeap->GetDescriptorHeap()->GetCPUDescriptorHandleForHeapStart();
    commanList->OMSetRenderTargets(1, &rtvHandle, false, &dsvHandle);
    //指定した深度で画面全体をクリアする
    commanList->ClearDepthStencilView(dsvHandle, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);

}

void DirectXCommon::PostCommandFor3DUI(SwapChain& swapChainClass, RtvDescriptorHeap* rtvDescriptorHeap )
{
    auto& renderTextureDataThermography = renderTexture_->GetRenderTextureData(RenderTexture::kThermography);
    barrierMain_.SettingBarrierRTVforSRV(renderTextureDataThermography.resource.Get());


    auto* ppm = PostProcessManager::GetInstance();

    ppm->ClearEffects(PostProcessManager::kModel);

    ppm->AddEffect(PSO::kEffectThermography, PostProcessManager::kModel);
    ppm->AddEffect(PSO::kEffectDissolve, PostProcessManager::kModel);

    //描画先を画面(バックバッファ)のRTVにする
    UINT backBufferIndex = swapChainClass.GetCurrentBackBufferIndex();

    //描画先を画面(バックバッファ)のRTVにする
    //UINT backBufferIndex = swapChainClass.GetCurrentBackBufferIndex();

    auto backBufferRTV = rtvDescriptorHeap->GetCPUDescriptorHandle(0);

    PostProcessManager::GetInstance()->Execute(PostProcessManager::kModel, backBufferRTV, &barrierMain_, kBlendModeMultiply);
   

}

void DirectXCommon::DrawRenderTexture(SwapChain& swapChainClass, RtvDescriptorHeap* rtvDescriptorHeap)
{
    auto* ppm = PostProcessManager::GetInstance();

    PostProcessManager::Layer modelLayer = PostProcessManager::kModel;

    ppm->AddEffect(PSO::kEffectGrayScale, modelLayer);
    ppm->AddEffect(PSO::kEffectDepthBasedOutline, modelLayer);
    ppm->AddEffect(PSO::kEffectLuminanceBasedOutline, modelLayer);

    ppm->AddEffect(PSO::kEffectObjectIDBasedOutline, modelLayer);

    ppm->AddEffect(PSO::kEffectBoxFilter, modelLayer);
    ppm->AddEffect(PSO::kEffectGaussianFilter, modelLayer);
    ppm->AddEffect(PSO::kEffectRadialBlur, modelLayer);
    ppm->AddEffect(PSO::kEffectMosaic, modelLayer);
    ppm->AddEffect(PSO::kEffectVignette, modelLayer);
    //ppm.AddEffect(PSO::kEffectRandom);
    ppm->AddEffect(PSO::kEffectThermography, modelLayer);
    ppm->AddEffect(PSO::kEffectDissolve, modelLayer);

    //描画先を画面(バックバッファ)のRTVにする
    UINT backBufferIndex = swapChainClass.GetCurrentBackBufferIndex();

    auto backBufferRTV = rtvDescriptorHeap->GetCPUDescriptorHandle(backBufferIndex);

    ppm->Execute(modelLayer, backBufferRTV, &barrierMain_, kBlendModeMultiply);

}

void DirectXCommon::RenderTexturePostDraw(DepthTexture* depthTexture)
{


    if (Input::IsTriggerMouse(0)) {
        Vector2Int pos = Input::GetCursorPositionInt();
        renderTexture_->CopyClickPixelCommand(pos.x, pos.y, false);
    }
    Vector2Int center = { static_cast<int>(Window::GetClientWidth()*0.5f) , static_cast<int>(Window::GetClientHeight() *0.5f)};

    renderTexture_->CopyClickPixelCommand(center.x, center.y, true);

    SettingDepthBarrier(depthTexture,false);

    auto& renderTextureData = renderTexture_->GetRenderTextureData(RenderTexture::kNormal0);
    barrierMain_.SettingBarrierRTVforSRV(renderTextureData.resource.Get());

    auto& renderTextureDataThermography = renderTexture_->GetRenderTextureData(RenderTexture::kThermography);
    barrierMain_.SettingBarrierRTVforSRV(renderTextureDataThermography.resource.Get());

    // ID用テクスチャのバリアを元に戻す
    auto& renderTextureDataID = renderTexture_->GetRenderTextureData(RenderTexture::kObjectID);
    barrierMain_.SettingBarrierRTVforSRV(renderTextureDataID.resource.Get());
}



void DirectXCommon::SettingIdTextureBarrierPost()
{
    SettingObjectIdTextureBarrier(D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
}

void DirectXCommon::SettingObjectIdTextureBarrier(D3D12_RESOURCE_STATES stateBefore, D3D12_RESOURCE_STATES stateAfter)
{
    auto& renderTextureDataID = renderTexture_->GetRenderTextureData(RenderTexture::kObjectID);

    barrierMain_.SettingBarrier(
        renderTextureDataID.resource.Get(),
        stateBefore,
        stateAfter
    );
}

void DirectXCommon::SettingIdTextureBarrierPre()
{
    SettingObjectIdTextureBarrier(D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_COPY_SOURCE);
}

void DirectXCommon::PreDraw(SwapChain& swapChainClass,CommandListManager& commandListManager)
{
    auto* commanList = commandListManager.GetCommandList(CommandListManager::kMain);

    //TransitionBarrierの設定
    barrierMain_.SettingBarrier(
        swapChainClass.GetCurrentResource(),
        D3D12_RESOURCE_STATE_PRESENT,
        D3D12_RESOURCE_STATE_RENDER_TARGET);
    const auto& rtvHandle = swapChainClass.GetHandle();

    commanList->OMSetRenderTargets(1, &rtvHandle, false, nullptr);
    //指定した色で画面全体をクリアする
    Vector4 color = renderTexture_->GetColor();
    float clearColor[] = { color.x,color.y,color.z,color.w };
    commanList->ClearRenderTargetView(rtvHandle, clearColor, 0, nullptr);

}

void DirectXCommon::RenderTextureForSpritePreDraw(CommandListManager& commandListManager)
{

    auto* commanList = commandListManager.GetCommandList(CommandListManager::kMain);

    auto& renderTextureDataNormal = renderTextureForSprite_->GetRenderTextureData(RenderTexture::kNormal0);
    auto& renderTextureDataThermography = renderTextureForSprite_->GetRenderTextureData(RenderTexture::kThermography);

    D3D12_CPU_DESCRIPTOR_HANDLE rtvHandles[2];
    rtvHandles[0] = renderTextureDataNormal.resource.rtvHandleCPU;
    rtvHandles[1] = renderTextureDataThermography.resource.rtvHandleCPU;

    // SRVからRTVへバリア遷移
    barrierMain_.SettingBarrierSRVforRTV(renderTextureDataNormal.resource.Get());
    barrierMain_.SettingBarrierSRVforRTV(renderTextureDataThermography.resource.Get());

    // スプライト描画用のRTVをセット (深度バッファは不要なら nullptr)
    commanList->OMSetRenderTargets(2, rtvHandles, false, nullptr);

    //指定した色で画面全体をクリアする
    float clearColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    commanList->ClearRenderTargetView(rtvHandles[0], clearColor, 0, nullptr);
    commanList->ClearRenderTargetView(rtvHandles[1], clearColor, 0, nullptr);

}

void DirectXCommon::RenderTextureForSpritePostDraw()
{// RTVからSRVへバリア遷移（これでPostProcessManagerがテクスチャとして読み込めるようになる）
    auto& renderTextureDataNormal = renderTextureForSprite_->GetRenderTextureData(RenderTexture::kNormal0);
    auto& renderTextureDataThermography = renderTextureForSprite_->GetRenderTextureData(RenderTexture::kThermography);

    barrierMain_.SettingBarrierRTVforSRV(renderTextureDataNormal.resource.Get());
    barrierMain_.SettingBarrierRTVforSRV(renderTextureDataThermography.resource.Get());
}

// =============================================================================================
void DirectXCommon::InitializeDevice()
{
#ifdef _DEBUG
    ComPtr <ID3D12Debug1> debugController = nullptr;
    if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debugController)))) {
        //デバッグレイヤーを有効化する
        debugController->EnableDebugLayer();
        //さらにGPU側でもチェックを行うようにする
        debugController->SetEnableGPUBasedValidation(TRUE);
    }
#endif

    //DXGIFactoryの生成
    dxgiFactory_.Create();
    LogFile::Log("CreateDXGIFactory\n");

    //使用するアダプタ(GPU)を決定する
    gpu_.SettingGPU(dxgiFactory_);
    LogFile::Log("Set GPU\n");

    device_ = std::make_unique<Device>(gpu_);
#ifdef _DEBUG
    debugError_.Create(device_->GetDevice());
    LogFile::Log("SetDebugError\n");
#endif
    LogFile::Log("DirectXCommon PreInitialize");
}

void DirectXCommon::InitializeRenderTexture(CommandListManager& commandListManager,RtvDescriptorHeap* rtvDescriptorHeap, CbvSrvUavDescriptorHeap* srvDescriptorHeap)
{
    renderTexture_ = std::make_unique<RenderTexture>();
    auto* commanList = commandListManager.GetCommandList(CommandListManager::kMain);

    renderTexture_->SetCommandListAndSrvDescriptorHeap(commanList, srvDescriptorHeap);
    //グレー
    renderTexture_->Create(device_.get(), rtvDescriptorHeap, {0.5f,0.5f,0.5f,1.0f});

    //スプライト用のレンダーテクスチャを作成
    renderTextureForSprite_ = std::make_unique<RenderTexture>();
    renderTextureForSprite_->SetCommandListAndSrvDescriptorHeap(commanList, srvDescriptorHeap);
    renderTextureForSprite_->Create(device_.get(), rtvDescriptorHeap, { 0.0f,0.0f,0.0f,0.0f });

    auto* ppm = PostProcessManager::GetInstance();

    PostProcessManager::Layer modelLayer = PostProcessManager::kModel;
    //Executeまでにこれをセットしておく
    ppm->SetRenderTexture(renderTexture_.get(), modelLayer);
}

void DirectXCommon::UpdateRenderTexture(CbvSrvUavDescriptorHeap* srvDescriptorHeap)
{

#ifdef USE_IMGUI
    ImGui::Begin("PostEffect Viewer");

    // 例：表示したいSRVのインデックス番号
    for (auto& textureData : renderTexture_->GetRenderTextureDatas()) {
        DebugUI::CheckSRVTexture(textureData.resource.srvIndex, srvDescriptorHeap);
    }

    ImGui::End();

#endif
}
