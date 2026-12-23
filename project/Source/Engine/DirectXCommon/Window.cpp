#include "Window.h"

#include"ImGuiClass.h"
//ComPtr(コムポインタ)
#include<wrl.h>
#include<cassert>

#include<d3d12.h>
#include<dxgi1_6.h>
#pragma comment(lib,"d3d12.lib")
#pragma comment(lib,"dxgi.lib")
//libのリンクはヘッダに書いてはいけない
//任意のひとつのcppに記述するかプロジェクトの設定で行う
//libのリンク includeのすぐ後ろに書くとよい
#pragma comment(lib,"winmm.lib")

#include"Input.h"
#include"Log.h"

int32_t Window::clientWidth_ = 1280;
int32_t Window::clientHeight_ = 720;
bool Window::isWindowForeground_ = true;
bool Window::isSetForeground_ = false;

bool Window::isWindowActive_ = true;

// ウィンドウプロシージャ
LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {

#ifdef USE_IMGUI

    //ImGuiにメッセージを渡す
    if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wparam, lparam)) {
        return true;
    }

#endif

    //メッセージに応じてゲーム固有の処理を行う
    switch (msg) {
        //ウィンドウが破棄された
    case WM_DESTROY:
        //OSに対して、アプリの終了を伝える
        PostQuitMessage(0);
        return 0;
    case WM_DROPFILES:
#ifdef USE_IMGUI
        ImGuiClass::DropFiles(wparam);
#endif
        break;
    case WM_CHAR:
        // ここで文字を渡す 
        Input::PushChar(static_cast<char32_t>(wparam));
        break;
    }

    //標準メッセージ処理を行う
    return DefWindowProc(hwnd, msg, wparam, lparam);
}


bool Window::ProcessMessage()
{
    MSG msg{};
    //Windowにメッセージが来ていたら最優先で処理させる
    if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    //メッセージが来たら終了する
    if (msg.message == WM_QUIT) {
        LogFile::Log("Quit Window");
        return true;
    }

    return false;
}

bool Window::ExecuteCommandHidden(const std::wstring& commandLine, DWORD& exitCode)
{

    STARTUPINFOW startupiInfow{};
    startupiInfow.cb = sizeof(startupiInfow);
    startupiInfow.dwFlags = STARTF_USESHOWWINDOW;
    startupiInfow.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION processInformation{};

    std::wstring cmd = commandLine;

    BOOL success = CreateProcessW(
        nullptr,//アプリケーション名
        cmd.data(),//コマンドライン文字列
        nullptr,//プロセスセキュリティ属性
        nullptr,//スレッドセキュリティ属性
        FALSE,//ハンドルの継承なし
        CREATE_NO_WINDOW,//コンソールウィンドウを作成しない
        nullptr,//環境変数
        nullptr,//カレントディレクトリ
        &startupiInfow,
        &processInformation
    );

    if (!success) {
        return false;
    }

    //（std::systemと同じ同期動作）プロセス終了まで待つ
    WaitForSingleObject(processInformation.hProcess, INFINITE);
    //終了コードの取得
    GetExitCodeProcess(processInformation.hProcess, &exitCode);
    //ハンドルを閉じる
    CloseHandle(processInformation.hProcess);
    CloseHandle(processInformation.hThread);

    return true;
}

bool Window::GetWindowForeGround()
{
    return isWindowForeground_;
}

bool Window::GetWindowActive()
{
    return isWindowActive_;
}

void Window::SetForegroundFlag(const bool flag)
{
    isSetForeground_ = flag;
}

void Window::SetWindowForeground()
{

    // ゲームを表示・復帰
    ShowWindow(hwnd_, IsIconic(hwnd_) ? SW_RESTORE : SW_SHOW);

    HWND  foregroundHWnd = GetForegroundWindow();
    if (foregroundHWnd == hwnd_) {
        return;
    }
    if (foregroundHWnd) {


        ShowWindow(foregroundHWnd, SW_MINIMIZE);

        RECT rect;
        if (GetWindowRect(foregroundHWnd, &rect)) {

            POINT oldPos;
            GetCursorPos(&oldPos);

            int clickX = rect.left + 100;
            int clickY = rect.top + 10;
            SetCursorPos(clickX, clickY);
            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
            SetCursorPos(oldPos.x, oldPos.y);
        }

    }

    BringWindowToTop(hwnd_);
    SetWindowPos(hwnd_, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

    DWORD currentThreadId = GetCurrentThreadId();
    DWORD foregroundThreadId = GetWindowThreadProcessId(foregroundHWnd, nullptr);

    bool attached = false;
    if (foregroundThreadId != 0 && foregroundThreadId != currentThreadId) {
        attached = (AttachThreadInput(currentThreadId, foregroundThreadId, TRUE) != 0);
    }


    SetForegroundWindow(hwnd_);
    SetActiveWindow(hwnd_);
    //Windowが一つの時はいらないが、同じアプリ内でWindowをフォーカスするという関数があるんやって～
    SetFocus(hwnd_);

    if (attached) {
        AttachThreadInput(currentThreadId, foregroundThreadId, FALSE);
    }
}

Window::Window(const std::wstring& title, const int32_t& clientWidth, const int32_t& clientHeight)
{
    clientWidth_ = clientWidth;
    clientHeight_ = clientHeight;

    //システムタイマーの分解能を上げる
    timeBeginPeriod(1);

    //main関数の先頭でComの初期化を行う
    HRESULT hr = CoInitializeEx(0, COINIT_MULTITHREADED);
    assert(SUCCEEDED(hr));

#pragma region ウィンドウクラスの登録

    //ウィンドウプロシージャ
    wc_.lpfnWndProc = WindowProc;
    //ウィンドウクラス名
    wc_.lpszClassName = L"ButtobiEngineWindowClass";
    //インスタンスハンドル
    wc_.hInstance = GetModuleHandle(nullptr);
    //カーソル
    wc_.hCursor = LoadCursor(nullptr, IDC_ARROW);

    //ウィンドウクラス名を登録する
    RegisterClass(&wc_);

#pragma endregion

#pragma region ウィンドウサイズの設定

    //ウィンドウサイズを表す構造体にクライアント領域を入れる
    RECT wrc = { 0,0,clientWidth_,clientHeight_ };

    //  ウィンドウのスタイルを設定
    // WS_POPUP は枠線やタイトルバーが一切ないポップアップウィンドウを作ります
    //DWORD windowStyle = WS_POPUP | WS_VISIBLE;

    DWORD  windowStyle = WS_OVERLAPPEDWINDOW;
    //クライアント領域をもとに実際のサイズにwrcを変更してもらう
    AdjustWindowRect(&wrc, windowStyle, false);

#pragma endregion

#pragma region ウィンドウの生成と表示


    //ウィンドウの生成
    //CreateWindowの戻り値であるHWNDはウィンドウハンドルを呼びウィンドウを表す識別子である
    hwnd_ = CreateWindowW(
        wc_.lpszClassName,         // 利用するクラス名
        title.c_str(),                   // タイトルバーの文字(何でもいい)
        windowStyle,      // よく見るウィンドウスタイル
        CW_USEDEFAULT,            // 表示X座標(Windowsに任せる)
        CW_USEDEFAULT,            // 表示Y座標(WindowsOsに任せる)
        wrc.right - wrc.left,     // ウィンドウ横幅
        wrc.bottom - wrc.top,      // ウィンドウ縦幅
        nullptr,                  // 親ウィンドウハンドル
        nullptr,                  // メニューハンドル
        wc_.hInstance,             // インスタンスハンドル
        nullptr);                 // オプション



    //ウィンドウを表示する
    ShowWindow(hwnd_, SW_SHOW);


#pragma endregion 

    LogFile::Log("Create WindowClass");
}

void Window::Finalize()
{
    CloseWindow(hwnd_);
    CoUninitialize();

    LogFile::Log("Finalize WindowClass");
}

void Window::Update()
{
    //Windowを最前面にする
    if (isSetForeground_) {
        SetWindowForeground();
        isSetForeground_ = false;
    }

    //ウィンドウが最前面かを調べる
    JudgeWindowForeground();
    //アクティブか調べる
    JudgeWindowActive();
}

void Window::JudgeWindowForeground()
{
    HWND  hWnd = GetForegroundWindow();
    isWindowForeground_ = (hwnd_ = hWnd) ? true : false;
}

void Window::JudgeWindowActive()
{
    HWND hWnd = GetActiveWindow();
    isWindowActive_ = (hwnd_ = hWnd) ? true : false;
}

