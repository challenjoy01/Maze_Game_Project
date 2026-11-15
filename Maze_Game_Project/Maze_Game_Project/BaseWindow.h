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
* @details 창 만들기를 담당하는 추상 클래스.
* @author challenjoy01
*/
class BaseWindow
{
private:
protected:
	BaseWindow

	/**
	* @brief RegisterClass에 등록할 WndProc
	* @details RegisterClass에 등록할 WndProc. 실제로 실행하는 WndProc를 리턴한다.
	* @param[in] hWnd 메시지를 받을 윈도우의 핸들
	* @param[in] message 발생한 메시지 종류
	* @param[in] wParam 메시지 부가정보
	* @param[in] lParam 메시지 부가정보
	* @return this_pointer->WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) 실제 실행되는 WndProc 본체
	* @note 이 함수 내에서 win->멤버클래스->멤버함수 형태로 만드는 것보다 일반 멤버 함수로 연결하는 것이 깔끔하다고 판단하여 이렇게 만들었습니다.
	* 이 함수 하나로 끝내고 싶다면 win->멤버클래스->멤버함수 형태로도 구현 가능합니다.
	* @author challenjoy01
	*/
	static LRESULT CALLBACK StaticWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
	/**
	* @brief MainUIRegisterClass에 등록할 WndProc에 연결될 WndProc 실행부
	* @details MainUIRegisterClass에 등록할 WndProc에 연결될 WndProc 실행부. 실제로 실행하는 WndProc이다
	* @param[in] hWnd 메시지를 받을 윈도우의 핸들
	* @param[in] message 발생한 메시지 종류
	* @param[in] wParam 메시지 부가정보
	* @param[in] lParam 메시지 부가정보
	* @author challenjoy01
	*/
	LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
public:
};

