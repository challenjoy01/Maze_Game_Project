#include "MapWindow.h"

/**
* @file
* @brief 맵 창 클래스를 구현한 소스 파일.
* @details 맵 창 클래스를 구현한 소스 파일.
* @author challenjoy01
*/


LRESULT MapWindow::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        setUpMapWindow();
        resizeBitmap(hWnd, lParam);
    }
    break;
    case WM_SIZE:
    {
        resizeBitmap(hWnd, lParam);
    }
    break;
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        // 메뉴 선택을 구문 분석합니다:
        switch (wmId)
        {
        case IDM_ABOUT:
            //DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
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
        /// 화면 그리기
        updateGameWindow(hdc);
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
        //PostQuitMessage(0);
    {
        deleteGdiplusObject();
        deleteGraphics();
    }
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}



void MapWindow::drawMap(HDC bitmap_DC)
{
    for (int i_x = 0; i_x < MAZE_SIZE; i_x++)
    {
        for (int i_y = 0; i_y < MAZE_SIZE; i_y++)
        {
            int index = i_x * MAZE_SIZE + i_y;
            int x = maze_block[index].getStandingBlockX();
            int y = maze_block[index].getStandingBlockY();
            int type = maze_block[index].getBlockType();
            // 그릴 때 RECT 구조체만 넘겨서 바로 채움
            RECT rect = {
            (x * client_width) / MAZE_SIZE,
            (y * client_width) / MAZE_SIZE,
            ((x + 1) * client_width) / MAZE_SIZE,
            ((y + 1) * client_width) / MAZE_SIZE
            };

            if (type == BLOCK_TYPE_WALL)
            {
                FillRect(bitmap_DC, &rect, wall_brush);
            }
            else if (type == BLOCK_TYPE_EMPTY)
            {
                FillRect(bitmap_DC, &rect, road_brush);
            }
        }// for
    }// for

    /// 테스트 코드
    /*
    for (int i = 0; i < MAZE_ROAD_COUNT; i++)
    {
        int index = map.maze_road[i].x * MAZE_SIZE + map.maze_road[i].y;
        int x = maze_block[index].getStandingBlockX();
        int y = maze_block[index].getStandingBlockY();
        wchar_t buffer[128]; // 문자열을 담을 버퍼

        wsprintf(buffer, L"%d", i);
        TextOut(hdc, x * width, y * width, buffer, lstrlenW(buffer));
    }
    */
    //HBRUSH redBrush = CreateSolidBrush(RGB(255, 0, 0));
    //RECT rect = { map.testx * width, map.testy * width, map.testx * width + width, map.testy * width + width };
    //FillRect(hdc, &rect, redBrush);
    //DeleteObject(redBrush);
}

void MapWindow::drawObject(HDC bitmap_DC)
{
    int x = 0;
    int y = 0;
    for (int index = 0; index < game_obj->dynamic_object.size(); index++)
    {
        if (game_obj->dynamic_object[index]->getIsAlive() == 0)
        {
            continue;
        }
        x = game_obj->dynamic_object[index]->getStandingBlockX();
        y = game_obj->dynamic_object[index]->getStandingBlockY();
        // 그릴 때 RECT 구조체만 넘겨서 바로 채움
        Gdiplus::Rect rect = {
        (x * client_width) / MAZE_SIZE,
        (y * client_width) / MAZE_SIZE,
        (((x + 1) * client_width) - (x * client_width)) / MAZE_SIZE,
        (((y + 1) * client_width) - (y * client_width)) / MAZE_SIZE
        };

        if (index == 0)
        {
            bitmap_graphics->FillEllipse(player_brush, rect);
        }
        else
        {
            bitmap_graphics->FillEllipse(enemy_brush, rect);
        }   
    }

    for (int index = 0; index < game_obj->static_object.size(); index++)
    {
        x = game_obj->static_object[index]->getStandingBlockX();
        y = game_obj->static_object[index]->getStandingBlockY();
        // 그릴 때 RECT 구조체만 넘겨서 바로 채움
        Gdiplus::Rect rect = {
        (x * client_width) / MAZE_SIZE,
        (y * client_width) / MAZE_SIZE,
        (((x + 1) * client_width) - (x * client_width)) / MAZE_SIZE,
        (((y + 1) * client_width) - (y * client_width)) / MAZE_SIZE
        };

        bitmap_graphics->FillEllipse(item_brush, rect);
    }
}

void MapWindow::drawBitmap(HDC bitmap_DC)
{
    /// 화면 하얀색으로 지우기
    bitmap_graphics->Clear(Gdiplus::Color(255, 255, 255, 255));
    drawMap(bitmap_DC);
    drawObject(bitmap_DC);

    /// 방문하지 않은 section에 맵 그림자 그리기
    for (int index = 0; index < game_obj->visited_section.size(); index++)
    {
        /// 방문하지 않았을 경우
        if (game_obj->visited_section[index] == 0)
        {
            int x = 0;
            int y = 0;
            if (index != 0)
            {
                x = index % (MAZE_SIZE / VISIBLE_BLOCK_COLS);
                y = index / (MAZE_SIZE / VISIBLE_BLOCK_COLS);
            }

            RECT rect = {
            (x * client_width) / (MAZE_SIZE / VISIBLE_BLOCK_COLS),
            (y * client_height) / (MAZE_SIZE / VISIBLE_BLOCK_ROWS),
            ((x + 1) * client_width) / (MAZE_SIZE / VISIBLE_BLOCK_COLS),
            ((y + 1) * client_height) / (MAZE_SIZE / VISIBLE_BLOCK_ROWS)
            };
            FillRect(bitmap_DC, &rect, wall_brush);
        }
    }
}

void MapWindow::setUpMapWindow()
{
    player_brush = new Gdiplus::SolidBrush(Gdiplus::Color(255, 0, 0, 255));
    enemy_brush = new Gdiplus::SolidBrush(Gdiplus::Color(255, 255, 0, 0));
    item_brush = new Gdiplus::SolidBrush(Gdiplus::Color(255, 0, 255, 0));
}

void MapWindow::deleteGdiplusObject()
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
}


MapWindow::MapWindow(GameObject* game_obj)
{
    this->game_obj = game_obj;
    this->maze_block = game_obj->maze_block;
	window_background_color = CreateSolidBrush(RGB(100, 100, 100));
	window_name = L"MapWindow";
	window_style_ex = WS_EX_DLGMODALFRAME; // 입체적인 이중 테두리를 적용한 대화 상자 형태 프레임 스타일 적용
	window_id = (HMENU)MAP_WINDOW_ID;	
}

MapWindow::~MapWindow()
{
    DeleteObject(wall_brush);
    DeleteObject(road_brush);
}

void MapWindow::resizeWindow(HWND hWnd)
{
	/// 부모 창 크기 구하기
	RECT temp_rect;
	GetClientRect(hWnd, &temp_rect);
	LONG temp_rect_width = temp_rect.right - temp_rect.left;
	LONG temp_rect_height = temp_rect.bottom - temp_rect.top;

	/// 정해진 비율에 맞춰 창 크기 구해서 저장(화면 떨림을 막기 위해 int 형변환 실시)
	window_rect.left = temp_rect.right - (int)((window_height_ratio + window_margin_ratio) * temp_rect_height);
	window_rect.right = temp_rect.right - (int)(window_margin_ratio * temp_rect_height);
	window_rect.top = window_margin_ratio * temp_rect_height;
	window_rect.bottom = (int)((window_height_ratio + window_margin_ratio) * temp_rect_height);

    /// 구한 위치, 크기를 이용해 창 재조정
    MoveWindow(my_hWnd, window_rect.left, window_rect.top, window_rect.right - window_rect.left, window_rect.bottom - window_rect.top, TRUE);
    //InvalidateRect(my_hWnd, NULL, FALSE);
}
