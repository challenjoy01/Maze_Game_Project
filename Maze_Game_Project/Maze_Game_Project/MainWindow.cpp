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
        map.makeMaze();
        maze_block = map.getMazeBlock();
    }
    break;
    case WM_SIZE:
    {
        map_window.resizeWindow(hWnd);
        status_window.resizeWindow(hWnd);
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
        HBRUSH wallBrush = CreateSolidBrush(RGB(50, 50, 50));
        HBRUSH roadBrush = CreateSolidBrush(RGB(255, 255, 255));
        int width = 20;
        // TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...
        for (int i_x = 0; i_x < MAZE_SIZE; i_x++)
        {
            for (int i_y = 0; i_y < MAZE_SIZE; i_y++)
            {
                int index = i_x * MAZE_SIZE + i_y;
                int x = maze_block[index].getCol();
                int y = maze_block[index].getRow();
                int type = maze_block[index].getBlockType();
                if (type == BLOCK_TYPE_WALL)
                {
                    // 그릴 때 RECT 구조체만 넘겨서 바로 채움
                    RECT rect = { x * width, y * width, x * width + width, y * width + width };
                    FillRect(hdc, &rect, wallBrush);
                }
                else if (type == BLOCK_TYPE_EMPTY)
                {
                    RECT rect = { x * width, y * width, x * width + width, y * width + width };
                    FillRect(hdc, &rect, roadBrush);
                }
            }// for
        }// for
        for (int i = 0; i < MAZE_ROAD_COUNT; i++)
        {
            int index = map.maze_road[i].x * MAZE_SIZE + map.maze_road[i].y;
            int x = maze_block[index].getCol();
            int y = maze_block[index].getRow();
            wchar_t buffer[128]; // 문자열을 담을 버퍼
            
            wsprintf(buffer, L"%d", i);
            TextOut(hdc, x * width, y * width, buffer, lstrlenW(buffer));
        }
        HBRUSH redBrush = CreateSolidBrush(RGB(255, 0, 0));

        RECT rect = { map.testx * width, map.testy * width, map.testx * width + width, map.testy * width + width };
        FillRect(hdc, &rect, redBrush);
        DeleteObject(redBrush);
        DeleteObject(wallBrush);
        DeleteObject(roadBrush);
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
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


