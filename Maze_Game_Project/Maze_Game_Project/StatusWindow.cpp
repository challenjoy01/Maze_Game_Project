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
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
    {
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

}

StatusWindow::StatusWindow()
{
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