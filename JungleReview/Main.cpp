#include "pch.h"
//#include "ImGuiConsole.h"
//
//// Renderer
#include "SceneRenderer.h"
#include "D3D11RHI.h"
//#include "SceneLoader.h"
//#include "UIManager.h"
//
//// Input Manager
//#include "InputManager.h"
//#include "StaticMeshActor.h"
//#include "Picking.h"
//
//#include "World.h"


float CLIENTWIDTH = 1024.0f;
float CLIENTHEIGHT = 1024.0f;


void GetViewportSize(HWND hWnd)
{
    RECT clientRect{};
    GetClientRect(hWnd, &clientRect);

    CLIENTWIDTH = clientRect.right - clientRect.left;
    CLIENTHEIGHT = clientRect.bottom - clientRect.top;

    if (CLIENTWIDTH <= 0) CLIENTWIDTH = 1;
    if (CLIENTHEIGHT <= 0) CLIENTHEIGHT = 1;
}

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    // InputManager에 먼저 메시지 전달 (ImGui보다 먼저)
    //UInputManager::GetInstance().ProcessMessage(hWnd, message, wParam, lParam);

    // ImGui 처리
    if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
    {
        return true;
    }

    switch (message)
    {
    case WM_SIZE:
        GetViewportSize(hWnd); // 창 크기 바뀔 때 전역 갱신

        // Renderer의 뷰포트 갱신
        //if (auto world = UUIManager::GetInstance().GetWorld())
        //{
        //    if (auto renderer = world->GetRenderer())
        //    {
        //        UINT newWidth = static_cast<UINT>(CLIENTWIDTH);
        //        UINT newHeight = static_cast<UINT>(CLIENTHEIGHT);
        //        // Single, consistent resize path (handles RTV/DSV + viewport)
        //        static_cast<D3D11RHI*>(renderer->GetRHIDevice())->ResizeSwapChain(newWidth, newHeight);
        //    }
        //}
        break;
    case WM_DESTROY:
        // Signal that the app should quit
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }

    return 0;
}

void InitManager(HWND hWnd)
{
    // Renderer Class를 생성합니다.
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
#if defined(_MSC_VER) && defined(_DEBUG)
    // Enable CRT debug heap and automatic leak check on exit
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_DEBUG);
    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG);
    _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_DEBUG);
    // _CrtSetBreakAlloc(0); // Uncomment and set alloc ID to break on specific leak
#endif

    // _CrtSetBreakAlloc(346);

    // 윈도우 클래스 이름
    WCHAR WindowClass[] = L"JungleWindowClass";

    // 윈도우 타이틀바에 표시될 이름
    WCHAR Title[] = L"GTL Review";

    // 각종 메시지를 처리할 함수인 WndProc의 함수 포인터를 WindowClass 구조체에 넣는다.
    WNDCLASSW wndclass = { 0, WndProc, 0, 0, 0, 0, 0, 0, 0, WindowClass };

    // 윈도우 클래스 등록
    RegisterClassW(&wndclass);

    // 1024 X 1024 크기에 윈도우 생성
    HWND hWnd = CreateWindowExW(0, WindowClass, Title, WS_POPUP | WS_VISIBLE | WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1920, 1080,
        nullptr, nullptr, hInstance, nullptr);

    //종횡비 계산
    GetViewportSize(hWnd);
    
    FD3D11RHI d3d11RHI;
    d3d11RHI.Initialize(hWnd);
    FSceneRenderer renderer(&d3d11RHI);
    
    {
        
        //======================================================================================================================      
        LARGE_INTEGER Frequency;
        QueryPerformanceFrequency(&Frequency);

        LARGE_INTEGER PrevTime, CurrTime;
        QueryPerformanceCounter(&PrevTime);
        



        bool bIsExit = false;
        while (bIsExit == false)
        {
            MSG msg;

            QueryPerformanceCounter(&CurrTime);

            // 프레임 간 시간 (초 단위)
            float DeltaSeconds = static_cast<float>(
                (CurrTime.QuadPart - PrevTime.QuadPart) / double(Frequency.QuadPart)
                );
            PrevTime = CurrTime;


            

            // 처리할 메시지가 더 이상 없을때 까지 수행
            while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);

                if (msg.message == WM_QUIT)
                {
                    bIsExit = true;
                    break;
                }
            }

            

            // 마우스 위치 실시간 출력 (매 60프레임마다)
            static int frameCount = 0;
            frameCount++;
            
        }

        

    } // end app scope: ensure destructors run before leak dump



#if defined(_MSC_VER) && defined(_DEBUG)
    // Explicit leak dump (also happens automatically due to _CRTDBG_LEAK_CHECK_DF)
    _CrtDumpMemoryLeaks();
#endif
    return 0;
}
