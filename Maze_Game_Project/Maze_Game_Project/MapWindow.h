#pragma once
#include "Resource.h"
#include "BaseWindow.h"

#define MAP_WINDOW_ID 1002 ///< 맵 창의 ID
/**
* @file
* @brief 맵 창 클래스를 구현한 헤더 파일.
* @details 맵 창 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/


/**
* @brief 맵 창 만들기를 담당하는 클래스.
* @details 맵 창 만들기를 담당하는 클래스.
* @author challenjoy01
*/
class MapWindow : public BaseWindow
{
private:
	float window_height_ratio = 0.35; ///< 이 창의 너비(부모 창의 몇 퍼센트인지 나타내는 비율 계수)
	float window_margin_ratio = 0.05; ///< 이 창과 부모 창 가장자리 사이의 여백 너비(부모 창의 몇 퍼센트인지 나타내는 비율 계수)
protected:
	/**
	* @brief 이 클래스 창의 메시지 처리기
	* @details 이 클래스 창의 메시지 처리기
	* @param[in] hWnd 메시지를 받을 윈도우의 핸들
	* @param[in] message 발생한 메시지 종류
	* @param[in] wParam 메시지 부가정보
	* @param[in] lParam 메시지 부가정보
	* @author challenjoy01
	*/
	LRESULT WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
public:
	/**
	* @brief 이 객체의 생성자
	* @details 아래의 멤버 변수를 초기화합니다.
	* 1. window_background_color
	* 2. window_name
	* 3. window_style_ex
	* 4. window_id
	* @author challenjoy01
	*/
	MapWindow();
	/**
	* @brief 창 크기 정의 및 재조정을 맡는 함수
	* @details 창 크기 정의 및 재조정을 맡는 함수
	* @param[in] hWnd 부모 창의 핸들
	* @author challenjoy01
	*/
	void resizeWindow(HWND hWnd);
};

