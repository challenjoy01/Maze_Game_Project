#pragma once
#include <Windows.h>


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
	* @brief 이 객체의 각종 상태를 업데이트 할 때 사용하는 함수
	* @details 이 객체의 각종 상태를 업데이트 할 때 사용하는 함수
	* @author challenjoy01
	*/
	virtual void update();
};

