#include "ButtobiEngine.h"

#include"DirectXCommon.h"
#include"TimeManager.h"
#include"Input.h"
#include"VibrateManager.h"
#include"Log.h"
#include"PSO.h"
#include"ComputeShaderPSO/ComputeShaderPSO.h"
#include"CompileShader/CompileShader.h"
#include"CrashHandler.h"

#include"SpriteCamera.h"
#include"ModelManager.h"

#include"DrawGrid.h"

#include"JsonFile.h"
#include"Sound.h"

#include"SceneManager.h"

#include"SceneFactory.h"
#include"ModelFactory.h"
#include"SoundFactory.h"
#include"TextureFactory.h"

#include"ObjectManager/ObjectManager.h"
#include"Particle/ParticleEmitter.h"

#include"DebugUI.h"

#include"PostProcessManager/PostProcessManager.h"


#include"DebugCamera.h"
#include"Animation/SkinCluster.h"
#include"Font/Font.h"

void ButtobiEngine::Create(const std::wstring& title, const int32_t clientWidth, const int32_t clientHeight) {


    //誰も捕捉しなかった場合に(Unhandled),捕捉する関数を登録
    //main関数始まってすぐに登録すると良い
    SetUnhandledExceptionFilter(ExportDump);
    //ログファイルの生成
    logFile_ = std::make_unique<LogFile>();
    //WindowClassの生成f
    wc_ = std::make_unique<Window>(title, clientWidth, clientHeight);
    //InputClassの生成
    input_ = std::make_unique<Input>();
    input_->Initialize(*wc_);

    //コントローラーの振動管理
    VibrateManager::Initialize();
    //FPSや時間管理の生成
    time_ = std::make_unique<TimeManager>();

    //DirectXCommon
    directXCommon_ = std::make_unique<DirectXCommon>();
    directXCommon_->InitializeDevice();

    //コマンドリスト管理
    commandListManager_ = std::make_unique<CommandListManager>(*directXCommon_->GetDeviceClass(), *wc_);
    //バリアの設定
    directXCommon_->InitializeBarrier(*commandListManager_);
    //リソース作成前にデバイスをセットする
    ResourceFactory::SetDevice(directXCommon_->GetDeviceClass());

    //スワップチェインの生成
    swapChainClass_ = std::make_unique<SwapChain>(*wc_, directXCommon_->GetDXGIFactory().GetDxgiFactory(), commandListManager_->GetCommandQueue());

    BaseDescriptor::SetDevice(directXCommon_->GetDeviceClass());
    //rtvManagerの生成
    rtvDescriptorHeap_ = std::make_unique<RtvDescriptorHeap>();
    //dsvDescriptorHeap_の生成
    dsvDescriptorHeap_ = std::make_unique<DsvDescriptorHeap>();
    //SRV管理
    srvDescriptorHeap_ = std::make_unique<CbvSrvUavDescriptorHeap>();

    //RTV管理クラスができた段階でSwapChainのRTVを生成する
    swapChainClass_->CreateResource(*directXCommon_->GetDeviceClass(), rtvDescriptorHeap_.get());

    //シェーダーコンパイル
    dxcCompiler_ = std::make_unique<DxcCompiler>();

    //深度テクスチャの作成
    depthTexture_ = std::make_unique<DepthTexture>();
    depthTexture_->SetDevice(directXCommon_->GetDeviceClass());
    depthTexture_->CreateResource(srvDescriptorHeap_.get(), wc_->GetClientWidth(), wc_->GetClientHeight());
    depthTexture_->InitializeDepthStencilView(dsvDescriptorHeap_.get());

#ifdef USE_IMGUI
    //ImGuiの初期化。
    imGuiClass_.Initialize(
        *wc_,
        srvDescriptorHeap_.get(),
        *directXCommon_->GetDeviceClass(),
        *swapChainClass_
    );
    LogFile::Log("InitImGui");
#endif

    auto* mainCommandList = commandListManager_->GetCommandList(CommandListManager::kMain);
    auto* loadCommandList = commandListManager_->GetCommandList(CommandListManager::kLoad);

    directXCommon_->InitializeRenderTexture(*commandListManager_, rtvDescriptorHeap_.get(), srvDescriptorHeap_.get());
    //ポストプロセス管理の生成
    auto* ppm = PostProcessManager::GetInstance();
    ppm->Create(mainCommandList, srvDescriptorHeap_.get(), depthTexture_.get());
    LogFile::Log("Create PostProcessManager");

    auto* pso = PSO::GetInstance();
    pso->SetDxcCompiler(dxcCompiler_.get());
    pso->SetDevice(directXCommon_->GetDeviceClass());
    pso->CreateALLPSO();
    LogFile::Log("CreatePSO");

    auto* csPso = ComputeShaderPSO::GetInstance();
    //改造の余地あり
    csPso->CreatePSO(directXCommon_->GetDeviceClass(), dxcCompiler_.get(), pso->GetRootSignature());

#pragma region//LightManager
    //方向ライト管理の作成
    directionalLightManager_ = std::make_unique<DirectionalLightManager>();
    //ポイントライト管理の作成
    pointLightManager_ = ::std::make_unique<PointLightManager>(srvDescriptorHeap_.get());
    //スポットライト管理の作成
    spotLightManager_ = ::std::make_unique<SpotLightManager>(srvDescriptorHeap_.get());
#pragma endregion


#pragma region //LoaderやFactory
    //サウンド管理
    Sound::Initialize();
    LogFile::Log("Initialize Sound");

    //テクスチャ管理
    texture_ = std::make_unique<Texture>();
    texture_->Initialize();
    texture_->SetCommandListAndSrvDescriptorHeap(loadCommandList, srvDescriptorHeap_.get());

    //共通のスプライト
    spriteCommon_ = std::make_unique<SpriteCommon>();
    //PSOの設定と初期化
    spriteCommon_->Initialize(pso->GetRootSignature());

    Sprite::SetCommandListAndSrvDescriptorHeap(
        mainCommandList,
        srvDescriptorHeap_.get()
    );

    //スプライト用カメラ
    SpriteCamera::Initialize(static_cast<float>(wc_->GetClientWidth()), static_cast<float>(wc_->GetClientHeight()));
    LogFile::Log("Initialize　SpriteCamera");

    //アイキャッチの作成
    eyeCatch_ = std::make_unique<EyeCatch>();
    eyeCatch_->Initialize();

    // ここまでの kLoad に積まれたテクスチャ転送コマンドを一旦GPUにキックして完了を待つ
    commandListManager_->CloseLoadCommandList(CommandListManager::kLoad);

}

void ButtobiEngine::Update() {


    if (Window::ProcessMessage()) {
        endRequest_ = true;
    }
    wc_->Update();
    //キーボード情報の取得開始
    input_->Update();
#ifdef USE_IMGUI
    //ImGuiにここからフレームが始まる旨を伝える
    imGuiClass_.FrameStart();

#endif



}

void ButtobiEngine::UpdateEyeCatch()
{
    eyeCatch_->Update(true);
}

void ButtobiEngine::GameUpdate()
{
    VibrateManager::Update();
    SceneManager::Update();
    //オブジェクト管理の更新
    ObjectManager::GetInstance()->Update();

    auto* camera = SceneManager::GetCurrentCamera();
#ifdef _DEVELOP

    if (camera) {
        directXCommon_->SettingIdTextureBarrierPre();
        //カメラがあるならクリックする
        ObjectManager::GetInstance()->ClickObject(*camera);
        directXCommon_->SettingIdTextureBarrierPost();
    }
   ;
    DebugUI::ShowMainViewPort(srvDescriptorHeap_.get(), directXCommon_->GetRenderTexture()->GetRenderTextureData(RenderTexture::kNormal1).resource.srvIndex);

#endif //_DEVELOP
    if (camera) {
        // パーティクル管理の更新
        particleManager_->Update(*camera);
    }

    //gpuParticleEmitter_->Update();

    auto* ppm = PostProcessManager::GetInstance();

    if (camera) {
        ppm->SetPostEffectMaterialCamera(camera, PostProcessManager::kSprite);
        ppm->SetPostEffectMaterialCamera(camera, PostProcessManager::kModel);
    }
    //ポストエフェクトの更新
    ppm->Update();
    //ポストプロセス用の更新
    directXCommon_->UpdateRenderTexture(srvDescriptorHeap_.get());
}



void ButtobiEngine::Debug()
{
#ifdef USE_IMGUI

    ImGui::Begin("ButtobiEngine");

    DebugUI::CheckFPS();
    SceneManager::Debug();
    DebugUI::CheckInput();
    DebugUI::CheckLights();
    DebugUI::CheckJsonFile();
    DebugUI::CheckParticle(particleManager_.get());
    DebugUI::CheckPostEffect();

    ImGui::End();

    //Loaderをここで
    imGuiClass_.DrawModelLoaderWindowAndCheckDroppedFile(srvDescriptorHeap_.get());
    //深度テクスチャのDebug
    depthTexture_->DebugViewer(srvDescriptorHeap_.get());

#endif // USE_IMGUI

}

void ButtobiEngine::Load()
{

    // キック後、非同期ロード用に kLoad コマンドリストを再準備（リセット）する
    commandListManager_->PrepareCommand(CommandListManager::kLoad);
    // ロード用（テクスチャ転送などに使う場合）
    auto* mainCommandList = commandListManager_->GetCommandList(CommandListManager::kMain);
    auto* loadCommandList = commandListManager_->GetCommandList(CommandListManager::kLoad);
    auto* pso = PSO::GetInstance();


    //テキストの初期化
    freeTypeManager_ = std::make_unique<FreeTypeManager>();
    freeTypeManager_->SetCommandListAndSrvDescriptorHeap(loadCommandList, srvDescriptorHeap_.get());
    freeTypeManager_->SetDevice(directXCommon_->GetDeviceClass());
    Font::SetCommandListAndSrvDescriptorHeap(mainCommandList, srvDescriptorHeap_.get());

    LogFile::Log("Set SrvDescriptorHeap to FreeType\n");

    //Texture読み込み
    TextureFactory::Load();
    LogFile::Log("LoadAllTexture");

    //音声の読み込み
    SoundFactory::Load();
    LogFile::Log("LoadAllSound");

    //JsonFileの読み込み
    JsonFile::LoadAllJsonFile();
    LogFile::Log("LoadAllJsonFile");

    //モデル読み込み
    ModelFactory::Load();
    LogFile::Log("LoadAllModel");

    //プリミティブ生成
    primitiveFactory_ = std::make_unique<PrimitiveFactory>();
    primitiveFactory_->CreateAllPrimitive();
    LogFile::Log("CreatePrimitive");
    TagFactory::Set();   //タグの作成

#pragma endregion


    //スキンの設定
    Skin::SetSrvDescriptorHeap(srvDescriptorHeap_.get());

    //オブジェクト管理の初期化
    ObjectManager::GetInstance()->SetRenderTextureForModel(directXCommon_->GetRenderTexture());
    ObjectManager::GetInstance()->SetCommandListAndSrvDescriptorHeap(
        mainCommandList,
        srvDescriptorHeap_.get()
    );
    ObjectManager::GetInstance()->Initialize();


#ifdef _DEVELOP
    //グリッド描画
    DrawGrid::Create();
#endif

    //パーティクル管理
    particleManager_ = std::make_unique<ParticleManager>();
    //一旦後でRootSignatureについて考える
    particleManager_->Create(pso->GetRootSignature());
    particleManager_->SetCommandListAndSrvDescriptorHeap(loadCommandList, srvDescriptorHeap_.get());
    particleManager_->CreateAll();
    //パーティクルエミッターへのセット
    ParticleEmitter::SetParticleManager(particleManager_.get());

    LogFile::Log("CreateParticleManager");


    gpuParticleManager_ = std::make_unique<GPUParticleManager>();
    gpuParticleManager_->Create(PSO::GetRootSignature(), srvDescriptorHeap_.get(), loadCommandList);
    gpuParticleManager_->Initialize();

    /// @brief GPUパーティクルエミッター
    gpuParticleEmitter_ = std::make_unique<GPUParticleEmitter>();
    GPUParticleEmitter::SetCommandListAndCbvSrvUavDescriptorHeap(loadCommandList, srvDescriptorHeap_.get());
    gpuParticleEmitter_->Create();
    gpuParticleEmitter_->SetParticleGroup(gpuParticleManager_->GetGroup());
#ifdef _DEVELOP
    // デバッグカメラの初期化
    DebugCamera::GetInstance()->Create();

#endif //_DEVELOP

    // =============================================
    // シーンの生成
    // =============================================
    SceneFactory::Create();

    SceneFactory::SetFirstScene();

    //ポストプロセス管理にカメラを設定する
    auto* camera = SceneManager::GetCurrentCamera();
    auto* ppm = PostProcessManager::GetInstance();
    if (camera) {
        ppm->SetPostEffectMaterialCamera(camera, PostProcessManager::kSprite);
        ppm->SetPostEffectMaterialCamera(camera, PostProcessManager::kModel);
        LogFile::Log("Set RenderTexture Camera");
    } else {
        ppm->SetPostEffectMaterialCamera(DebugCamera::GetInstance(), PostProcessManager::kModel);
        ppm->SetPostEffectMaterialCamera(DebugCamera::GetInstance(), PostProcessManager::kSprite);
        LogFile::Log("Set Debug Camera");
    }

    //Load用のコマンドを閉じる
    commandListManager_->CloseLoadCommandList(CommandListManager::kLoad);

    // ==========================================
    // 初期化完了後、メインループでの描画用に mainCommandList に切り替える
    // ==========================================
    freeTypeManager_->SetCommandListAndSrvDescriptorHeap(mainCommandList, srvDescriptorHeap_.get());


    Sprite::SetCommandListAndSrvDescriptorHeap(
        mainCommandList,
        srvDescriptorHeap_.get()
    );
    texture_->SetCommandListAndSrvDescriptorHeap(mainCommandList, srvDescriptorHeap_.get());
    particleManager_->SetCommandListAndSrvDescriptorHeap(mainCommandList, srvDescriptorHeap_.get());
    GPUParticleEmitter::SetCommandListAndCbvSrvUavDescriptorHeap(mainCommandList, srvDescriptorHeap_.get());
    gpuParticleManager_->SetCommandList(mainCommandList);

    LogFile::Log("LoopStart");
}

ButtobiEngine::~ButtobiEngine()
{
}

void ButtobiEngine::Run() {

    Initialize();

    // =============================================
    // ウィンドウのxボタンが押されるまでループ メインループ
    // =============================================

    while (true) {

        //ループを抜ける
        if (IsEndRequest()) {
            break;
        }

        Update();

        Debug();

        Draw();

    }

    Finalize();

}

void ButtobiEngine::PreCommandSet() {

#ifdef USE_IMGUI
    //ImGuiの内部コマンドを生成する
    imGuiClass_.Render();
#endif
    //ポストエフェクトの前設定
    directXCommon_->RenderTexturePreDraw(*commandListManager_, dsvDescriptorHeap_.get(), depthTexture_.get());

    //SRV管理の描画前処理
    srvDescriptorHeap_->PreDraw(commandListManager_->GetCommandList(CommandListManager::kMain));

    commandListManager_->SetViewPortAndScissorRect();
}

void ButtobiEngine::GameDraw()
{
#ifdef _DEVELOP

    DrawGrid::Draw();

#endif //_DEVELOP
    // シーンの描画
    SceneManager::DrawModel();

    // カメラ
    auto* camera = SceneManager::GetCurrentCamera();
    //生成オブジェクト描画
    if (camera) {
        ObjectManager::GetInstance()->Draw(*camera);
    }

    //パーティクルの描画
    particleManager_->Draw();
    //GPUパーティクルの描画
    if (camera) {
        gpuParticleManager_->Draw(*camera);
    }


}

void ButtobiEngine::PostCommandSet(const bool isLoadEnd) {

    auto* commandList = commandListManager_->GetCommandList(CommandListManager::kMain);
    //ポストエフェクトのあと設定
    directXCommon_->RenderTexturePostDraw(depthTexture_.get());
    //描画前処理
    directXCommon_->PreDraw(*swapChainClass_, *commandListManager_);
    //SRV管理の描画前処理
    srvDescriptorHeap_->PreDraw(commandList);
    //ビューポートとシザー
    commandListManager_->SetViewPortAndScissorRect();

    // スプライトの描画
    if (isLoadEnd) {
        //ポストエフェクト
        directXCommon_->DrawRenderTexture(*swapChainClass_, rtvDescriptorHeap_.get());
      
        directXCommon_->PrepareDepthFor3DUI(*swapChainClass_, *commandListManager_, dsvDescriptorHeap_.get(), depthTexture_.get());

        SceneManager::Draw3DUI();

        directXCommon_->SettingDepthBarrier(depthTexture_.get(), false);


        SceneManager::DrawSprite();

    } else {
        Sprite::PreDraw();
        eyeCatch_->Draw();
    }

#ifdef USE_IMGUI
    //諸々の描画処理が終了タイミングでImGuiの描画コマンドを積む
    imGuiClass_.DrawImGui(commandList);

#endif // _DEBUG
    commandListManager_->PostDraw(directXCommon_->GetMainBarrier(), *swapChainClass_);

    //時間の更新を入れる
    time_->Update();
    //次のコマンド準備をする
    commandListManager_->PrepareCommand(CommandListManager::kMain);


    //フォントの使用をリセットする
    freeTypeManager_->ResetFontUsage();
};

void ButtobiEngine::Finalize() {

    //デバッグカメラの終了処理
    DebugCamera::GetInstance()->Finalize();
    //パーティクルの終了処理
    particleManager_->Finalize();

    //モデルの終了処理
    ModelManager::Finalize();

    AnimationManager::Finalize();

    ObjectManager::GetInstance()->Clear();
    //オブジェクトの開放
    ObjectManager::GetInstance()->Finalize();

#ifdef _DEVELOP
    //グリッドを解放
    DrawGrid::Finalize();
#endif
    //プリミティブ生成工場の終了処理
    primitiveFactory_->Finalize();

    //テキストの終了処理
    freeTypeManager_->Finalize();

    //音の終了処理
    Sound::Finalize();
    //スプライトの終了処理
    spriteCommon_->Finalize();

    //テクスチャの終了処理
    texture_->Finalize();

    //シーンマネージャーの終了処理
    SceneManager::Finalize();

#pragma region//LightManagerの終了処理

    //スポットライトの終了処理
    spotLightManager_->Finalize();

    //ポイントライトの終了処理
    pointLightManager_->Finalize();

    //方向ライトの終了処理
    directionalLightManager_->Finalize();

#pragma endregion
    //ComputeShader用PSO
    ComputeShaderPSO::GetInstance()->Finalize();
    //PSOの解放
    PSO::GetInstance()->Finalize();
    //ポストプロセスマネージャーの終了処理
    PostProcessManager::GetInstance()->Finalize();

#ifdef USE_IMGUI
    //ImGuiの終了処理 ゲームループが終わったら行う
    imGuiClass_.ShutDown();
#endif

    //深度テクスチャのリセット
    depthTexture_.reset();
    //DSVのリセット
    dsvDescriptorHeap_.reset();
    //SRVManagerのリセット
    srvDescriptorHeap_.reset();
    //RTVManagerのリセット
    rtvDescriptorHeap_.reset();

    //DirectXCommonのリセット
    directXCommon_->Finalize();
    directXCommon_.reset();

    //バイブレーションの終了処理
    VibrateManager::Finalize();
    //時間
    time_.reset();

    //入力クラスの終了処理
    input_.reset();
    //ウィンドウクラスの終了処理
    wc_->Finalize();
    wc_.reset();
    //ログファイルのリセット

    logFile_.reset();

}
