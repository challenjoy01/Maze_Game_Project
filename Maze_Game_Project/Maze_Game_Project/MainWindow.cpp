#include "MainWindow.h"

/**
* @file
* @brief 메인 창 클래스를 구현한 소스 파일.
* @details 메인 창 클래스를 구현한 소스 파일.
* @author challenjoy01
*/

// 정보 대화 상자의 메시지 처리기.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}




LRESULT MainWindow::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        createAllChildWindows(hWnd);
        //game_obj.setGameObjects();
    }
    break;
    case WM_SIZE:
    {
        map_window.resizeWindow(hWnd);
        status_window.resizeWindow(hWnd);
        resizeBitmap(hWnd, lParam);
        resizeUpdate(lParam);
    }
    break;
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        // 메뉴 선택을 구문 분석합니다:
        switch (wmId)
        {
        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        // TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
    {
        deleteGraphics();
        PostQuitMessage(0);
    }
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

void MainWindow::drawBitmap(HDC bitmap_DC)
{

}

MainWindow::MainWindow()
{

}


ATOM MainWindow::RegisterWindowClass()
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = StaticWndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInst;
    wcex.hIcon = LoadIcon(hInst, MAKEINTRESOURCE(IDI_MAZEGAMEPROJECT));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_MAZEGAMEPROJECT);
    wcex.lpszClassName = window_name;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

HWND MainWindow::createNewWindow()
{
    my_hWnd = CreateWindowExW(0, window_name, szTitle, WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, /// 메인 윈도우 스타일 | 자식 창 영역 안그리기
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInst, this);

    return my_hWnd;
}


void MainWindow::setAllRegisterClass()
{
    RegisterWindowClass();
    map_window.RegisterWindowClass();
    status_window.RegisterWindowClass();
}


void MainWindow::createAllChildWindows(HWND hWnd)
{
    map_window.resizeWindow(hWnd);
    status_window.resizeWindow(hWnd);
    map_window.createNewWindow(hWnd);
    status_window.createNewWindow(hWnd);
}


void MainWindow::setup(WCHAR* szWindowClass, WCHAR* szTitle, HINSTANCE hInst)
{
    /// hInst 초기화
    BaseWindow::setup(hInst);
    map_window.setup(hInst);
    status_window.setup(hInst);

    /// 메인 창 이름과 제목 표시줄 텍스트 초기화
    window_name = szWindowClass;
    this->szTitle = szTitle;
}


void MainWindow::resizeUpdate(LPARAM lParam)
{
    client_width = LOWORD(lParam);
    client_height = HIWORD(lParam);

    game_obj.resizeUpdate(lParam);
}

