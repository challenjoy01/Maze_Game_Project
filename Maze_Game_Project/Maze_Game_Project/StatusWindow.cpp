#include "StatusWindow.h"

/**
* @file
* @brief 하단 정보 바 창 클래스를 구현한 소스 파일.
* @details 하단 정보 바 창 클래스를 구현한 소스 파일.
* @author challenjoy01
*/


LRESULT StatusWindow::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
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
        updateGameWindow(hdc);
        /*
        wchar_t buffer[128]; // 문자열을 담을 버퍼

        swprintf_s(buffer, L"Logical x %d Logical y %d standing x %d standing y %d", 
            game_obj->player->getAttack(),
            game_obj->player->getHp(),
            game_obj->player->getSkillCountBreakBlock(),
            game_obj->player->getSkillCountRandomTeleport());
        TextOut(hdc, 10, 10, buffer, lstrlenW(buffer));

        swprintf_s(buffer, L"Logical x %d Logical y %d standing x %d standing y %d",
            game_obj->dynamic_object[1]->getAttack(),
            game_obj->dynamic_object[1]->getHp(),
            game_obj->dynamic_object[1]->getStandingBlockX(),
            game_obj->dynamic_object[1]->getStandingBlockY());
        TextOut(hdc, 10, 50, buffer, lstrlenW(buffer));
        */
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
    {
        DeleteObject(hp_brush);
        hp_brush = nullptr;
        deleteGraphics();
    }
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

void StatusWindow::drawBitmap(HDC bitmap_DC)
{
    bitmap_graphics->Clear(Gdiplus::Color(255, 252, 252, 252));
    wchar_t buffer[128]; // 문자열을 담을 버퍼

    /// 플레이어 정보 표시
    swprintf_s(buffer, L"Player");
    TextOut(bitmap_DC, client_width * 0.01, client_height * 0.01, buffer, lstrlenW(buffer));

    swprintf_s(buffer, L"HP %d", game_obj->player->getHp());
    TextOut(bitmap_DC, client_width * 0.01, client_height * 0.35, buffer, lstrlenW(buffer));

    
    swprintf_s(buffer, L"ATK : %d    SPEED : %.1f      사용 가능한 스킬 : Break Block(B키 후 SPACE) - %d회      Random Teleport(T키) - %d회",
        game_obj->player->getAttack(),
        game_obj->player->getSpeed(),
        game_obj->player->getSkillCountBreakBlock(),
        game_obj->player->getSkillCountRandomTeleport());
    TextOut(bitmap_DC, client_width * 0.01, client_height * 0.7, buffer, lstrlenW(buffer));

    int nearest_enemy_index = 1;
    int nearest_enemy_distance = 10000;
    /// 제일 가까운 적 정보 표시
    /// 표시할 적 인덱스 가져오기
    for (int index = 1; index < game_obj->dynamic_object.size(); index++)
    {
        int x = game_obj->dynamic_object[index]->getStandingBlockX();
        int y = game_obj->dynamic_object[index]->getStandingBlockY();
        if (nearest_enemy_distance > game_obj->distance_map[x][y].distance)
        {
            nearest_enemy_index = index;
            nearest_enemy_distance = game_obj->distance_map[x][y].distance;
        }
    }

    swprintf_s(buffer, L"Enemy %d", nearest_enemy_index);
    TextOut(bitmap_DC, client_width * 0.95, client_height * 0.01, buffer, lstrlenW(buffer));

    swprintf_s(buffer, L"HP %d", game_obj->dynamic_object[nearest_enemy_index]->getHp());
    TextOut(bitmap_DC, client_width * 0.95, client_height * 0.35, buffer, lstrlenW(buffer));

    swprintf_s(buffer, L"ATK : %d",
        game_obj->dynamic_object[nearest_enemy_index]->getAttack());
    TextOut(bitmap_DC, client_width * 0.95, client_height * 0.7, buffer, lstrlenW(buffer));

    /// 플레이어 HP바 테두리 그리기
    Rectangle(bitmap_DC, client_width * 0.05, client_height * 0.35, client_width * 0.25, client_height * 0.6);

    /// 적 HP바 테두리 그리기
    Rectangle(bitmap_DC, client_width * 0.74, client_height * 0.35, client_width * 0.94, client_height * 0.6);

    /// 펜, 브러시 교체
    old_pen = (HPEN)SelectObject(bitmap_DC, GetStockObject(NULL_PEN));
    old_brush = (HBRUSH)SelectObject(bitmap_DC, hp_brush);

    /// 플레이어 HP바 그리기
    float hp_bar_ratio = 0.05f + max_hp_bar_ratio * game_obj->player->getHp() / game_obj->player->getMaxHp();
    Rectangle(bitmap_DC, client_width * 0.05, client_height * 0.35, client_width * hp_bar_ratio, client_height * 0.6);


    /// 적 HP바 그리기
    float enemy_hp_bar_ratio = 0.74f + max_hp_bar_ratio * game_obj->dynamic_object[nearest_enemy_index]->getHp() / game_obj->dynamic_object[nearest_enemy_index]->getMaxHp();
    Rectangle(bitmap_DC, client_width * 0.74, client_height * 0.35, client_width * enemy_hp_bar_ratio, client_height * 0.6);

    /// 펜, 브러시 복구
    SelectObject(bitmap_DC, old_pen);
    SelectObject(bitmap_DC, old_brush);
    old_pen = nullptr;
    old_brush = nullptr;

}

StatusWindow::StatusWindow(GameObject* game_obj)
{
    this->game_obj = game_obj;
	window_background_color = CreateSolidBrush(RGB(100, 100, 100));
	window_name = L"StatusWindow";
	window_style_ex = WS_EX_DLGMODALFRAME; // 입체적인 이중 테두리를 적용한 대화 상자 형태 프레임 스타일 적용
	window_id = (HMENU)STATUS_WINDOW_ID;
}


void StatusWindow::resizeWindow(HWND hWnd)
{
	/// 부모 창 크기 구하기
	RECT temp_rect;
	GetClientRect(hWnd, &temp_rect);
	LONG temp_rect_width = temp_rect.right - temp_rect.left;
	LONG temp_rect_height = temp_rect.bottom - temp_rect.top;

	/// 정해진 비율에 맞춰 창 크기 조정(화면 떨림을 막기 위해 int 형변환 실시)
	window_rect.left = temp_rect.left;
	window_rect.top = (int)(temp_rect.bottom - (temp_rect_height * window_height_ratio));
	window_rect.right = temp_rect.right;
	window_rect.bottom = temp_rect.bottom;

    window_height = window_rect.bottom - window_rect.top;
    /// 구한 위치, 크기를 이용해 창 재조정
    MoveWindow(my_hWnd, window_rect.left, window_rect.top, window_rect.right - window_rect.left, window_rect.bottom - window_rect.top, TRUE);
    //InvalidateRect(my_hWnd, NULL, FALSE);


}

int StatusWindow::getWindowHeight()
{
    return window_height;
}