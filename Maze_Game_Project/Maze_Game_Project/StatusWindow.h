#pragma once
#include "Resource.h"
#include "BaseWindow.h"
#include "GameObject.h"
#include <cstdio>

#define STATUS_WINDOW_ID 1003
/**
* @file
* @brief 하단 정보 바 창 클래스를 구현한 헤더 파일.
* @details 하단 정보 바 창 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/


/**
* @brief 하단 정보 바 창 만들기를 담당하는 클래스.
* @details 하단 정보 바 창 만들기를 담당하는 클래스.
* @author challenjoy01
*/
class StatusWindow : public BaseWindow
{
private:
	float window_height_ratio = 0.1f; ///< 이 창의 높이 비율(부모 창의 몇 퍼센트인지 나타내는 비율 계수)
	int window_height = 0; ///< 이 창의 높이

	GameObject* game_obj = nullptr;		///< 메인 윈도우에서 선언한 게임 오브젝트 객체의 포인터

	float max_hp_bar_ratio = 0.2f;		///< HP바가 최대일 때 화면의 몇 퍼센트를 차지할지
	HPEN old_pen = nullptr;										/// HP바에 투명 테두리 적용할 때 펜 임시 저장할 용도의 HPEN
	HBRUSH hp_brush = CreateSolidBrush(RGB(255, 0, 0));			///< 길 그리기용 브러시		
	HBRUSH old_brush = nullptr;									///< 임시 보관 브러신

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
	/**
	* @brief 창에 그려야 할 내용들을 백버퍼 비트맵에 그리는 함수.
	* @details 창에 그려야 할 내용들을 백버퍼 비트맵에 그리는 함수.
	* @author challenjoy01
	*/
	void drawBitmap(HDC bitmap_DC);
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
	StatusWindow(GameObject* game_obj);
	/**
	* @brief 창 크기 정의 및 재조정을 맡는 함수
	* @details 창 크기 정의 및 재조정을 맡는 함수
	* @param[in] hWnd 부모 창의 핸들
	* @author challenjoy01
	*/
	void resizeWindow(HWND hWnd);
	/**
	* @brief 이 창의 높이를 반환하는 함수
	* @details 이 창의 높이를 반환하는 함수
	* @retunrn window_height 이 창의 높이
	* @author challenjoy01
	*/
	int getWindowHeight();
};

