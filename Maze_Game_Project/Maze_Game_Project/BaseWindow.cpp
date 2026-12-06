#include "BaseWindow.h"

/**
* @file
* @brief 창 만들기 추상 클래스를 구현한 소스 파일.
* @details 창 만들기 추상 클래스를 구현한 소스 파일.
* @author challenjoy01
*/


LRESULT CALLBACK BaseWindow::StaticWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    BaseWindow* class_pointer = nullptr; ///< 이번 메시지가 발생한 창을 담당하는 클래스의 주소를 저장할 포인터

    /// WM_NCCREATE -> 창의 외곽 프레임이 생성될 때 발생하는 메시지. 창 생성 시 최초로 실행되는 메시지이다.
    if (message == WM_NCCREATE)
    {
        /// CREATESTRUCT -> CreateWindow 계열 함수로 새 창을 만들 때 저장하는 초기 설정 정보들이 담겨 있는 구조체
        /// WM_NCCREATE나 WM_CREATE 메시지 발생 시 lParam으로 CREATESTRUCT의 포인터인 LPCREATESTRUCT가 넘어온다.
        /// CreateWindowEx의 마지막 인자로 사용자 정의 데이터(포인터)를 넘길 수 있는데 이걸로 창 객체 주소를 받아올 예정
        /// lpCreateParams로 받을 수 있음 
        CREATESTRUCT* create_window_information = (CREATESTRUCT*)lParam;
        class_pointer = (BaseWindow*)create_window_information->lpCreateParams;


        /// GWLP_USERDATA -> Get Window Long Pointer USERDATA. 
        /// 각 창을 만들었을 때 개발자가 창과 창의 객체 또는 정의 데이터를 연결해 저장할 수 있도록 만들어 놓은 공간
        /// 창 하나씩 하나의 포인터를 저장 가능한 딕셔너리 같은 존재이다.
        /// SetWindowLongPtr(창 핸들(HWND), GWLP_USERDATA, 포인터(LONG_PTR)로 저장하고
        /// GetWindowLongPtr(창 핸들(HWND), GWLP_USERDATA)로 저장한 객체 포인터를 사용할 수 있다.
        /// 이 함수에서는 창 객체를 저장하여 창 핸들을 통해 창 객체 포인터에 접근할 수 있도록 만든다.
        SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)class_pointer);
    }
    else
    {
        /// 이 창 객체 포인터를 저장
        class_pointer = (BaseWindow*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    }

    if (class_pointer != nullptr)
    {
        /// 포인터를 정상적으로 받았다면 해당 객체의 프로시저로 메시지 전송
        return class_pointer->WndProc(hWnd, message, wParam, lParam);
    }
    else
    {
        if (message != WM_GETMINMAXINFO) // 이 메시지가 먼저 뜰 수도 있음
        {
            // 디버그용 메시지박스 실행
            MessageBox(nullptr, L"포인터 없음", L"포인터 없음", MB_OK);
        }
    }

    /// 정의하지 않은 메시지 처리
    return DefWindowProc(hWnd, message, wParam, lParam);
}


ATOM BaseWindow::RegisterWindowClass()
{
    WNDCLASSEXW wcex = { 0 }; //등록하지 않은 값이 있으므로 미리 전체를 0으로 초기화


    wcex.cbSize = sizeof(WNDCLASSEX); // 구조체의 크기 설정 
    wcex.style = CS_HREDRAW | CS_VREDRAW; // 창의 크기가 변하면 다시 그리기, 입력 메시지 관련 설정
    wcex.lpfnWndProc = StaticWndProc; // 이 창에서 메시지가 발생하면 처리할 함수 지정 
    wcex.cbClsExtra = 0; // 클래스 여유 메모리. 보통은 0
    wcex.cbWndExtra = 0; // 윈도우 여유 메모리. 보통은 0 
    wcex.hInstance = hInst; // 인스턴스 핸들 

    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW); // 마우스 커서 스타일 
    wcex.hbrBackground = window_background_color; // 창 배경색 
    wcex.lpszClassName = window_name; // 이 창 이름 

    return RegisterClassExW(&wcex);
}


BaseWindow::BaseWindow()
{
    
}


BaseWindow::~BaseWindow()
{
    /// 비트맵 삭제
    deleteBitmap();

    /// 색 객체 삭제
    if (window_background_color != nullptr)
    {
        DeleteObject(window_background_color);
        window_background_color = nullptr;
    }
}


void BaseWindow::createNewWindow(HWND hWnd)
{
    my_hWnd = CreateWindowExW(
        window_style_ex,
        window_name,                   // RegisterClass에서 등록한 클래스 이름
        nullptr, // 창 상단 타이틀 바에 표시될 텍스트. 
        window_style, 
        window_rect.left, window_rect.top, // 창이 나타날 처음 화면 위치 (X, Y) - OS가 알아서 지정 
        window_rect.right - window_rect.left, window_rect.bottom - window_rect.top, // 창의 처음 가로, 세로 크기 (Width, Height) - OS가 알아서 지정 
        hWnd, // 부모 윈도우 핸들  
        window_id, // 자식 창의 ID
        hInst, // 이 창을 만드는 프로그램의 인스턴스 핸들 
        this // 추가 파라미터 - 이 객체의 주소
    );
}


HWND BaseWindow::getWindowHandle()
{
    return my_hWnd;
}


void BaseWindow::setup(HINSTANCE hInst)
{
    this->hInst = hInst;
}

void BaseWindow::resizeBitmap(HWND hWnd, LPARAM lParam)
{
    client_width = LOWORD(lParam);
    client_height = HIWORD(lParam);

    /// 기존 비트맵 삭제
    deleteBitmap();

    /// 현재 크기 비트맵을 다시 생성
    
    /// 비트맵과 비트맵용 hdc 생성을 위해 잠시만 생성하는 hdc
    HDC hdc = GetDC(hWnd);
    
    /// 메모리 그리기용 hdc 생성. 초기에는 1 * 1 크기의 흑백 비트맵을 가지고 있음
    bitmap_DC = CreateCompatibleDC(hdc);
    /// 화면과 동일한 설정의 백버퍼 비트맵 생성
    back_bitmap = CreateCompatibleBitmap(hdc, client_width, client_height);
    /// bitmap_DC가 가지고 있던 기본 비트맵을 back_bitmap과 교환한 후 보관
    old_bitmap = (HBITMAP)SelectObject(bitmap_DC, back_bitmap);

    /// 비트맵 DC로 graphics 생성, 안티엘리어싱 적용
    bitmap_graphics = new Gdiplus::Graphics(bitmap_DC);
    bitmap_graphics->SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

    //--------------------------------------폰트 관련 설정-------------------------------------//

    // 원하는 크기의 폰트 생성
    hFont = CreateFont(
        client_height * 0.25f,                        // 글자 높이
        0,                         // 글자 너비 (0이면 높이에 맞춰 자동 비율 조정)
        0, 0,                      // 기울기 각도
        FW_BOLD,                   // 굵기 (FW_BOLD : 굵게)
        FALSE, FALSE, FALSE,       // 이탤릭, 밑줄, 취소선 여부
        DEFAULT_CHARSET,           // 문자셋. 아래는 각종 스타일들
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY,
        DEFAULT_PITCH | FF_SWISS,
        L"맑은 고딕"               // 글꼴 이름
    );

    /// HDC에 폰트 적용 (기존 폰트 백업)
    old_font = (HFONT)SelectObject(bitmap_DC, hFont);

    /// 글자 배경 모드를 투명으로
    SetBkMode(bitmap_DC, TRANSPARENT); 

    ReleaseDC(hWnd, hdc);
}

void BaseWindow::deleteBitmap()
{
    /// 폰트가 없다면 return
    if (hFont == nullptr && old_font == nullptr)
    {
        return;
    }

    // 원래 폰트로 복구 및 해제
    SelectObject(bitmap_DC, old_font);
    old_font = nullptr;
    if (hFont != nullptr)
    {
        DeleteObject(hFont);
        hFont = nullptr;
    }
    
    /// HDC가 존재하지 않을 경우 return(백버퍼의 HDC, 비트맵, 보관용 비트맵은 언제나 한 번에 생성하고, 삭제한다고 가정하고 만들었음)
    if (bitmap_DC == nullptr)
    {
        return;
    }

    /// 백버퍼 HDC의 기본 비트맵 돌려준 후 변수 비우기
    SelectObject(bitmap_DC, old_bitmap);
    old_bitmap = nullptr;

    /// 백버퍼 비트맵 삭제
    DeleteObject(back_bitmap);
    back_bitmap = nullptr;

    /// 백버퍼 HDC 삭제
    DeleteDC(bitmap_DC);
    bitmap_DC = nullptr;
}

void BaseWindow::deleteGraphics()
{
    /// graphics가 존재하지 않을 경우 return
    if (bitmap_graphics == nullptr)
    {
        return;
    }

    ///graphics 제거
    delete bitmap_graphics;
    bitmap_graphics = nullptr;
}

void BaseWindow::updateGameWindow(HDC hdc)
{
    /// 비트맵에 그리기
    drawBitmap(bitmap_DC);
    /// 비트맵을 화면에 출력
    BitBlt(hdc, 0, 0, client_width, client_height, bitmap_DC, 0, 0, SRCCOPY);
}





void BaseWindow::update()
{

}
