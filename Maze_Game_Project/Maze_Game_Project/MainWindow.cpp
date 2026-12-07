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
        setUpMainWindow(hWnd);
        maze_block = game_obj.maze_block;
        //game_obj.setGameObjects();
        previous_time = GetTickCount64();   /// 윈도우가 부팅한 시점부터 지난 시간을 저장
        resizeBitmap(hWnd, lParam);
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
    case WM_TIMER:
    {
        if (wParam == 1)
        {
            update();
        }
    }
    break;
    case WM_KEYDOWN:
    {
        switch (wParam)
        {
            case 'T':
            {
                /// 일시 정지 상태가 아닐 경우 실행
                if (is_stop == 0)
                {
                    /// T키를 눌렀을 때 랜덤 순간이동 스킬 사용
                    game_obj.playerRandomTeleport();
                }
            }
            break;
            case 'B':
            {
                /// 일시 정지 상태가 아닐 경우 실행
                if (is_stop == 0)
                {
                    /// B키를 눌렀을 때 부수기 모드를 전환
                    game_obj.switchBreakBlockMode();
                }
            }
            break;
            case VK_SPACE:
            {
                /// 일시 정지 상태가 아닐 경우 실행
                if (is_stop == 0)
                {
                    /// 부수기 모드가 켜져 있을 때만 부수기 함수 실행
                    if (game_obj.getBreakBlockMode() == 1)
                    {
                        game_obj.breakLookingDirectionBlock();
                    }
                }
            }
            break;
            case 'Q':
            {
                /// Q키를 눌렀을 때 일시 정지 / 다시 시작을 전환
                if (is_stop == 0)
                {
                    KillTimer(hWnd, 1);
                    is_stop = 1;
                }
                else
                {
                    /// 60프레임 구현을 위한 타이머
                    SetTimer(hWnd, 1, 16, NULL);
                    is_stop = 0;
                    previous_time = GetTickCount64();
                }
            }
            break;
        }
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
        updateGameWindow(hdc);
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
    {
        deleteGdiplusObject();
        deleteGraphics();
        PostQuitMessage(0);
    }
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

void MainWindow::drawMap(HDC bitmap_DC)
{
    int block_half_width = game_obj.getBlockHalfWidth();
    int section = game_obj.getScreenSection();

    for (int i_x = 0; i_x < MAZE_SIZE; i_x++)
    {
        for (int i_y = 0; i_y < MAZE_SIZE; i_y++)
        {
            int index = i_x * MAZE_SIZE + i_y;
            
            if (maze_block[index].getSection() == section)
            {
                int x = maze_block[index].getStandingBlockX() % VISIBLE_BLOCK_COLS;
                int y = maze_block[index].getStandingBlockY() % VISIBLE_BLOCK_ROWS;
                int type = maze_block[index].getBlockType();
                // 그릴 때 RECT 구조체만 넘겨서 바로 채움
                RECT rect = {
                x * block_half_width * 2,
                y * block_half_width * 2,
                (x + 1) * block_half_width * 2,
                (y + 1) * block_half_width * 2
                };

                if (type == BLOCK_TYPE_WALL)
                {
                    FillRect(bitmap_DC, &rect, wall_brush);
                }
                else if (type == BLOCK_TYPE_EMPTY)
                {
                    FillRect(bitmap_DC, &rect, road_brush);
                }
            }
        }// for
    }// for
}

void MainWindow::drawObject(HDC bitmap_DC)
{
    int block_half_width = game_obj.getBlockHalfWidth();
    int section = game_obj.getScreenSection();
    /// 이 섹션이 가로로 어느 정도 위치에 있는지 계산
    int section_x = section % (MAZE_SIZE / VISIBLE_BLOCK_COLS);
    /// 이 섹션이 세로로 어느 정도 위치에 있는지 계산
    int section_y = section / (MAZE_SIZE / VISIBLE_BLOCK_COLS);

    float x = 0;
    float y = 0;
    float start_x = 0;
    float start_y = 0;
    float width = 0;
    float height = 0;
    /// 플레이어, 적 그리기
    for (int index = 0; index < game_obj.dynamic_object.size(); index++)
    {
        /// 죽었다면 다음 객체로 넘어가기
        if (game_obj.dynamic_object[index]->getIsAlive() == 0)
        {
            continue;
        }
        if (game_obj.dynamic_object[index]->getSection() == section)
        {
            /// rect 시작 좌표 = 논리적 좌표 - 0.5 - 구역이 시작하는 좌표 
            /// logical position은 중심값이므로 - 0.5로 보정 해줘야 함
            x = game_obj.dynamic_object[index]->getLogicalPositionX() - 0.5f - VISIBLE_BLOCK_COLS * section_x;
            y = game_obj.dynamic_object[index]->getLogicalPositionY() - 0.5f - VISIBLE_BLOCK_ROWS * section_y;
            start_x = x * (block_half_width * 2);
            start_y = y * (block_half_width * 2);
            width = block_half_width * 2;
            height = block_half_width * 2;
            
            /// 0이면 플레이어
            if (index == 0)
            {
                bitmap_graphics->FillEllipse(player_brush, start_x, start_y, width, height);
            }
            else
            {
                bitmap_graphics->FillEllipse(enemy_brush, start_x, start_y, width, height);
            }
        }
    }

    /// 아이템 그리기
    for (int index = 0; index < game_obj.static_object.size(); index++)
    {
        if (game_obj.static_object[index]->getSection() == section)
        {
            x = game_obj.static_object[index]->getLogicalPositionX() - 0.5f - VISIBLE_BLOCK_COLS * section_x;
            y = game_obj.static_object[index]->getLogicalPositionY() - 0.5f - VISIBLE_BLOCK_ROWS * section_y;
            
            start_x = x * (block_half_width * 2);
            start_y = y * (block_half_width * 2);
            width = block_half_width * 2;
            height = block_half_width * 2;

            bitmap_graphics->FillEllipse(item_brush, start_x, start_y, width, height);
        }
    }// for

    /// 블록 파괴 모드일 시 파괴할 장소에 표시
    if (game_obj.getBreakBlockMode() == 1)
    {
        POINT standing_point;
        standing_point.x = game_obj.player->getStandingBlockX();
        standing_point.y = game_obj.player->getStandingBlockY();

        POINT looking_block = Direction::getPointByDirection(standing_point, game_obj.player->getLookingDirection());

        /// 빈 칸이 아닐 경우에만 그리기
        if (game_obj.maze_block[looking_block.x * MAZE_SIZE + looking_block.y].getBlockType() != BLOCK_TYPE_EMPTY)
        {
            /// logical position은 중심값이므로 - 0.5로 보정 해줘야 함
            x = game_obj.maze_block[looking_block.x * MAZE_SIZE + looking_block.y].getStandingBlockX() - VISIBLE_BLOCK_COLS * section_x;
            y = game_obj.maze_block[looking_block.x * MAZE_SIZE + looking_block.y].getStandingBlockY() - VISIBLE_BLOCK_ROWS * section_y;
            start_x = x * (block_half_width * 2);
            start_y = y * (block_half_width * 2);
            width = block_half_width * 2;
            height = block_half_width * 2;

            bitmap_graphics->FillEllipse(break_block_brush, start_x, start_y, width, height);
        }
    }
}// drawObject

void MainWindow::drawBitmap(HDC bitmap_DC)
{
    /// 화면 검은색으로 지우기
    bitmap_graphics->Clear(Gdiplus::Color(255, 0, 0, 0));

    drawMap(bitmap_DC);
    drawObject(bitmap_DC);
}

void MainWindow::setUpMainWindow(HWND hWnd)
{
    player_brush = new Gdiplus::SolidBrush(Gdiplus::Color(255, 0, 0, 255));
    enemy_brush = new Gdiplus::SolidBrush(Gdiplus::Color(255, 255, 0, 0));
    item_brush = new Gdiplus::SolidBrush(Gdiplus::Color(255, 0, 255, 0));
    break_block_brush = new Gdiplus::SolidBrush(Gdiplus::Color(120, 255, 0, 0));
    /// 60프레임 구현을 위한 타이머
    SetTimer(hWnd, 1, 16, NULL);
}

void MainWindow::deleteGdiplusObject()
{
    if (player_brush != nullptr)
    {
        delete player_brush;
        player_brush = nullptr;
    }
    if (enemy_brush != nullptr)
    {
        delete enemy_brush;
        enemy_brush = nullptr;
    }
    if (item_brush != nullptr)
    {
        delete item_brush;
        item_brush = nullptr;
    }
    if (break_block_brush != nullptr)
    {
        delete break_block_brush;
        break_block_brush = nullptr;
    }
}

void MainWindow::updateData()
{
    /// 윈도우가 부팅한 시점부터 지난 시간을 현재 시간 변수에 저장
    current_time = GetTickCount64();   
    float delta_time = (current_time - previous_time) / 1000.0f;

    /// 플레이어 움직임 처리
    game_obj.movePlayer(delta_time);
    
    /// 적 움직임 처리
    game_obj.moveEnemy(delta_time);

    /// 플레이어, 적, 아이템 간의 충돌 이벤트 처리
    game_obj.touchEvent();

    /// 이동 및 이벤트 처리 후 각 객체들의 상태 변수들 갱신
    game_obj.updateData();

    /// 현재 시간을 과거 시간 변수에 저장
    previous_time = current_time;

    /// 게임이 끝났는지 검사

    /// 플레이어가 죽었을 때
    if (game_obj.player->getIsAlive() == 0)
    {
        /// 타이머 삭제
        KillTimer(getWindowHandle(), 1);
        MessageBox(NULL, L"플레이어 패배", L"플레이어 패배", MB_OK);
    }

    /// 모든 적이 죽었을 때
    /// 살아 있는 적 객체 수
    int alive_enemy_count = game_obj.dynamic_object.size() - 1;

    /// 적을 순회
    for (int index = 1; index < game_obj.dynamic_object.size(); index++)
    {
        /// 죽었다면
        if (game_obj.dynamic_object[index]->getIsAlive() == 0)
        {
            /// 카운트 까기
            alive_enemy_count--;
        }
    }
    /// 모든 적이 죽었다면 승리
    if (alive_enemy_count <= 0)
    {
        /// 타이머 삭제
        KillTimer(getWindowHandle(), 1);
        MessageBox(NULL, L"플레이어 승리", L"플레이어 승리", MB_OK);
    }
}/// updateData

void MainWindow::updateWindow()
{
    /// 모든 창 다시 그리기
    InvalidateRect(this->getWindowHandle(), NULL, FALSE);
    UpdateWindow(this->getWindowHandle());
    InvalidateRect(map_window.getWindowHandle(), NULL, FALSE);
    UpdateWindow(map_window.getWindowHandle());
    InvalidateRect(status_window.getWindowHandle(), NULL, FALSE);
    UpdateWindow(status_window.getWindowHandle());
}

void MainWindow::update()
{
    updateData();
    updateWindow();
}

MainWindow::MainWindow()
{

}

MainWindow::~MainWindow()
{
    DeleteObject(wall_brush);
    DeleteObject(road_brush);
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
    status_window_height = status_window.getWindowHeight();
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

