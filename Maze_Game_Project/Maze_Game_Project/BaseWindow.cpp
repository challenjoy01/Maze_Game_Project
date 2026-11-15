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

void BaseWindow::update()
{

}
