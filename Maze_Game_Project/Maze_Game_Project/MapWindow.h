#pragma once
#include "Resource.h"
#include "BaseWindow.h"
#include "GameDefine.h"
#include "GameObject.h"
#include "Map.h"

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
	float window_height_ratio = 0.35f; ///< 이 창의 너비(부모 창의 몇 퍼센트인지 나타내는 비율 계수)
	float window_margin_ratio = 0.05f; ///< 이 창과 부모 창 가장자리 사이의 여백 너비(부모 창의 몇 퍼센트인지 나타내는 비율 계수)

	//------------------------------------미로 그리기 관련 변수-----------------------------//
	HBRUSH wall_brush = CreateSolidBrush(RGB(50, 50, 50));		///< 벽 그리기용 브러시
	HBRUSH road_brush = CreateSolidBrush(RGB(255, 255, 255));	///< 길 그리기용 브러시		
	Gdiplus::SolidBrush* player_brush = nullptr; ///< 플레이어 그리기용 브러시
	Gdiplus::SolidBrush* enemy_brush = nullptr; ///< 적 그리기용 브러시
	Gdiplus::SolidBrush* item_brush = nullptr; ///< 아이템 그리기용 브러시
	
	GameObject* game_obj = nullptr;		///< 메인 윈도우에서 선언한 게임 오브젝트 객체의 포인터
	Block* maze_block = nullptr;		///< 메인 윈도우에서 선언한 미로 배열을 받아 저장하는 포인터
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
	* @brief 맵을 백버퍼 비트맵에 그리는 함수.
	* @details 맵을 백버퍼 비트맵에 그리는 함수.
	* @author challenjoy01
	*/
	void drawMap(HDC bitmap_DC);
	/**
	* @brief 오브젝트들을 백버퍼 비트맵에 그리는 함수.
	* @details 오브젝트들을 백버퍼 비트맵에 그리는 함수.
	* @author challenjoy01
	*/
	void drawObject(HDC bitmap_DC);
	/**
	* @brief 창에 그려야 할 내용들을 백버퍼 비트맵에 그리는 함수.
	* @details 창에 그려야 할 내용들을 백버퍼 비트맵에 그리는 함수.
	* @author challenjoy01
	*/
	void drawBitmap(HDC bitmap_DC);
	/**
	* @brief MapWindow 초기 설정 함수.
	* @details MapWindow 초기 설정 함수.
	* @author challenjoy01
	*/
	void setUpMapWindow();
	/**
	* @brief 사용한 Gdiplus 요소들을 삭제하는 함수.
	* @details 사용한 Gdiplus 요소들을 삭제하는 함수. GdiplusShutdown() 실행 전에 Gdiplus를 정리하기 위해 사용한다.
	* @author challenjoy01
	*/
	void deleteGdiplusObject();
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
	MapWindow(GameObject* game_obj);
	~MapWindow();
	/**
	* @brief 창 크기 정의 및 재조정을 맡는 함수
	* @details 창 크기 정의 및 재조정을 맡는 함수
	* @param[in] hWnd 부모 창의 핸들
	* @author challenjoy01
	*/
	void resizeWindow(HWND hWnd);
};

