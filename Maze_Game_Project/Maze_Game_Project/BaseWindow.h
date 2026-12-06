#pragma once
#include <Windows.h>
#include <unknwn.h>			// framework.h 내부 #define WIN32_LEAN_AND_MEAN로 인해 gdiplus에 필요한 몇몇 헤더들이 제외되어 직접 넣음 
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

/**
* @file
* @brief 창 만들기 추상 클래스를 구현한 헤더 파일.
* @details 창 만들기 추상 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 창 만들기를 담당하는 추상 클래스.
* @details 창 만들기를 담당하는 추상 클래스. 이런 방식으로 만드는 창은 반드시 CreateWindowEx로 만들고, 마지막 인수로 객체의 this 포인터를 넘겨야 한다.
* @author challenjoy01
*/
class BaseWindow
{
private:
protected:
	HWND my_hWnd = nullptr; ///< 이 창의 핸들
	HINSTANCE hInst = nullptr; ///< 인스턴스 핸들

	//------------------------------------------창 정보 멤버 변수------------------------------------------//
	HBRUSH window_background_color = nullptr; ///< 이 창의 배경 색. 생성자에서 초기화해야 한다
	LPCWSTR window_name = nullptr; ///< 이 창의 고유한 이름.
	DWORD window_style_ex = 0; ///< 창 생성 함수가 CreateWindow가 아니라 CreateWindowEx일 때 사용하는 확장 스타일
	DWORD window_style = WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS; ///< CreateWindow에 등록할 창 스타일 (순서대로 - 자식 창 지정 | 화면에 즉시 표시 | 자식 창의 영역은 제외하고 그리기 | 겹쳐진 형제 창의 영역에 그리지 못하도록 제한)
	HMENU window_id = nullptr; ///< 이 창의 ID.
	RECT window_rect = { 0 }; ///< 창의 영역을 저장할 RECT 구조체

	int client_width = 10; ///< 창의 너비를 저장하는 멤버 변수(0으로 초기화 했을 때 문제가 생길 수 있다고 판단되어 일단 10으로 초기화)
	int client_height = 10; ///< 창의 높이를 저장하는 멤버 변수(0으로 초기화 했을 때 문제가 생길 수 있다고 판단되어 일단 10으로 초기화)

	//----------------------------------------그래픽 처리를 위한 멤버 변수----------------------------------//
	HDC bitmap_DC = nullptr;						///< 비트맵에 그리기 위한 HDC
	HBITMAP back_bitmap = nullptr;					///< 백버퍼 비트맵
	HBITMAP old_bitmap = nullptr;					///< 사용할 비트맵과 교환된 bitmap_DC의 기본 비트맵을 보관하기 위한 비트맵
	Gdiplus::Graphics* bitmap_graphics = nullptr;	///< 비트맵에서 사용할 graphics 포인터

	HFONT hFont = nullptr;							///< 사용할 글자 스타일
	HFONT old_font = nullptr;						///< 임시 보관할 글자 스타일
	/**
	* @brief 이 프로세스에서 발생하는 메시지를 받을 최상위 WndProc. 여기서 메시지가 발생한 WndProc로 메시지를 전달한다. 모든 RegisterClass에는 이 함수를 등록한다.
	* @details 이 프로세스에서 발생하는 메시지를 받을 최상위 WndProc. static 이므로 1개만 존재하며 여기서 메시지가 발생한 WndProc로 메시지를 전달한다.
	* 모든 RegisterClass에는 이 함수를 등록한다. 자식 클래스에서 RegisterClass를 커스텀 할 가능성이 있으므로 protected에 배치했다.
	* @param[in] hWnd 메시지를 받을 윈도우의 핸들
	* @param[in] message 발생한 메시지 종류
	* @param[in] wParam 메시지 부가정보
	* @param[in] lParam 메시지 부가정보
	* @return this_pointer->WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) 실제 실행되는 WndProc 본체
	* @author challenjoy01
	*/
	static LRESULT CALLBACK StaticWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
	/**
	* @brief 자식 클래스에서 오버라이딩 해서 사용할 각 창의 메시지 처리기 
	* @details 자식 클래스에서 오버라이딩 해서 사용할 각 창의 메시지 처리기
	* @param[in] hWnd 메시지를 받을 윈도우의 핸들
	* @param[in] message 발생한 메시지 종류
	* @param[in] wParam 메시지 부가정보
	* @param[in] lParam 메시지 부가정보
	* @author challenjoy01
	*/
	virtual LRESULT WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) = 0;
public:
	/**
	* @brief 이 객체의 생성자
	* @details 
	* @author challenjoy01
	*/
	BaseWindow();
	/**
	* @brief 이 객체의 소멸자
	* @details
	* @author challenjoy01
	*/
	virtual ~BaseWindow();
	/**
	* @brief 창 형태 정의 및 창 등록 함수
	* @details 창 형태 정의 및 창 등록 함수
	* @author challenjoy01
	*/
	ATOM RegisterWindowClass();
	/**
	* @brief 상위 창이 있는 창 생성 함수
	* @details 상위 창이 있는 창 생성 함수
	* @param[in] hWnd 부모 창의 윈도우 핸들
	* @author challenjoy01
	*/
	virtual void createNewWindow(HWND hWnd);
	/**
	* @brief 이 객체의 창 핸들을 반환하는 함수
	* @details 이 객체의 창 핸들을 반환하는 함수
	* @return my_hWnd 자신의 창 핸들
	* @author challenjoy01
	*/
	HWND getWindowHandle();
	/**
	* @brief 객체 선언 시점에 초기화하지 못하는 멤버 변수들을 초기화하는 함수
	* @details 객체 선언 시점에 초기화하지 못하는 멤버 변수들을 초기화하는 함수.
	* 초기화하는 멤버 변수
	* 1. HINSTANCE hInst
	* @param[in] hInst 인스턴스 핸들
	* @author challenjoy01
	*/
	void setup(HINSTANCE hInst);
	/**
	* @brief 이 창에서 사용할 비트맵을 초기화하거나, 크기를 바꾸는 함수. WM_SIZE에서 사용한다.
	* @details 이 창에서 사용할 비트맵을 초기화하거나, 크기를 바꾸는 함수. WM_SIZE에서 사용하는 것을 상정하고 만들었으므로 다른 곳에서 사용하려면
	*  lParam 대신 width, height를 받아 오는 새로운 함수를 만들어야 한다.
	* @param[in] hWnd 이 창의 핸들
	* @param[in] hInst 재설정한 창 크기에 대한 정보를 담은 매개변수(WM_SIZE에서 실행했다고 가정했을 때)
	* @author challenjoy01
	*/
	void resizeBitmap(HWND hWnd, LPARAM lParam);
	/**
	* @brief 이 창에서 사용한 비트맵을 삭제하는 함수.
	* @details 이 창에서 사용한 비트맵을 삭제하는 함수. 
	* @author challenjoy01
	*/
	void deleteBitmap();
	/**
	* @brief 이 창에서 사용한 graphics를 삭제하는 함수. 반드시 사용한 창의 WM_DESTROY에서 실행시켜야 합니다.
	* @details 이 창에서 사용한 graphics를 삭제하는 함수. 반드시 사용한 창의 WM_DESTROY에서 실행시켜야 합니다.
	* @author challenjoy01
	*/
	void deleteGraphics();
	/**
	* @brief 창에 그려야 할 내용들을 백버퍼 비트맵에 그리는 함수. 자식 창에서 오버라이딩 해야합니다.
	* @details 창에 그려야 할 내용들을 백버퍼 비트맵에 그리는 함수. 자식 창에서 오버라이딩 해야합니다.
	* @author challenjoy01
	*/
	virtual void drawBitmap(HDC bitmap_DC) = 0;
	/**
	* @brief 창에 그려야 할 내용들을 백버퍼 비트맵에 그리고 화면에 출력하는 함수.
	* @details 창에 그려야 할 내용들을 백버퍼 비트맵에 그리고 화면에 출력하는 함수.
	* @param[in] hdc 화면의 DC 핸들
	* @author challenjoy01
	*/
	void updateGameWindow(HDC hdc);
	/**
	* @brief 이 객체의 각종 상태를 업데이트 할 때 사용하는 함수
	* @details 이 객체의 각종 상태를 업데이트 할 때 사용하는 함수
	* @author challenjoy01
	*/
	virtual void update();
};

