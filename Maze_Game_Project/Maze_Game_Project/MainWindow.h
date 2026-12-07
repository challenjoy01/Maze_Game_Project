#pragma once
#include "BaseWindow.h"
#include "MapWindow.h"
#include "StatusWindow.h"
#include "GameObject.h"
#include "Map.h"

#include "Resource.h"
#define MAX_LOADSTRING 100

/**
* @file
* @brief 메인 창 클래스를 구현한 헤더 파일.
* @details 메인 창 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 메인 창 만들기를 담당하는 클래스.
* @details 메인 창 만들기를 담당하는 클래스.
* @author challenjoy01
*/
class MainWindow : public BaseWindow
{
private:
	//------------------------------------게임 정보 객체--------------------------------------//
	GameObject game_obj;				///< 게임 객체들을 관리하는 객체
	Block* maze_block = nullptr;		///< 미로 배열을 받아 저장하는 포인터
	ULONGLONG previous_time = 0;		///< 바로 전 타이머가 실행된 시각을 저장하는 변수
	ULONGLONG current_time = 0;			///< 이번에 타이머가 실행된 시각을 저장하는 변수

	int is_stop = 0;					///< 멈춤 상태인지 아닌지를 구분하는 플래그. 1 - 멈춤 상태, 0 - 플레이 상태

	//------------------------------------자식 창 객체-----------------------------------------//
	MapWindow map_window{&game_obj}; ///< 지도를 표시하는 창 객체
	StatusWindow status_window{&game_obj}; ///< 상태와 능력치 등 정보를 표시하는 하단 창 객체

	int status_window_height = 0; ///< 하단 창 높이

	//-----------------------------------메인 창 멤버 변수들------------------------------------//
	LPCWSTR szTitle = nullptr; ///< 제목 표시줄 텍스트.

	//------------------------------------미로 그리기 관련 변수-----------------------------//
	HBRUSH wall_brush = CreateSolidBrush(RGB(50, 50, 50));		///< 벽 그리기용 브러시
	HBRUSH road_brush = CreateSolidBrush(RGB(255, 255, 255));	///< 길 그리기용 브러시		
	Gdiplus::SolidBrush* player_brush = nullptr; ///< 플레이어 그리기용 브러시
	Gdiplus::SolidBrush* enemy_brush = nullptr; ///< 적 그리기용 브러시
	Gdiplus::SolidBrush* item_brush = nullptr; ///< 아이템 그리기용 브러시
	Gdiplus::SolidBrush* break_block_brush = nullptr; ///< 부술 블럭 표시용 그리기용 브러시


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
	* @brief MainWindow 초기 설정 함수.
	* @details MainWindow 초기 설정 함수.
	* @param[in] hWnd 이 창의 핸들
	* @author challenjoy01
	*/
	void setUpMainWindow(HWND hWnd);
	/**
	* @brief 사용한 Gdiplus 요소들을 삭제하는 함수.
	* @details 사용한 Gdiplus 요소들을 삭제하는 함수. GdiplusShutdown() 실행 전에 Gdiplus를 정리하기 위해 사용한다.
	* @author challenjoy01
	*/
	void deleteGdiplusObject();
	/**
	* @brief 프레임마다 데이터를 업데이트하는 함수.
	* @details 프레임마다 데이터를 업데이트하는 함수.
	* @author challenjoy01
	*/
	void updateData();
	/**
	* @brief 프레임마다 화면을 업데이트하는 함수.
	* @details 프레임마다 화면을 업데이트하는 함수.
	* @author challenjoy01
	*/
	void updateWindow();
	/**
	* @brief 프레임마다 실행할 업데이트 함수.
	* @details 프레임마다 실행할 업데이트 함수.
	* @author challenjoy01
	*/
	void update();
public:
	MainWindow();
	~MainWindow();
	/**
	* @brief 창 형태 정의 및 창 등록 함수
	* @details 창 형태 정의 및 창 등록 함수
	* @author challenjoy01
	*/
	ATOM RegisterWindowClass();
	/**
	* @brief 창 생성 함수
	* @details 창 생성 함수. 인스턴스 핸들 초기화가 선행되어야 한다.
	* @return my_hWnd 이 창의 핸들
	* @author challenjoy01
	*/
	HWND createNewWindow();
	/**
	* @brief 프로그램의 모든 창을 정의 및 등록하는 함수
	* @details 프로그램의 모든 창을 정의 및 등록하는 함수. 최상위 부모 창과 자식 창들의 RegisterWindowClass를 실행한다.
	* @author challenjoy01
	*/
	void setAllRegisterClass();
	/**
	* @brief 프로그램의 모든 자식 창을 생성하는 함수
	* @details 프로그램의 모든 자식 창을 생성하는 함수. 최상위 부모 창과 자식 창들의 createNewWindow를 실행한다.
	* @param[in] hWnd 최상위 부모 창의 윈도우의 핸들
	* @author challenjoy01
	*/
	void createAllChildWindows(HWND hWnd);
	/**
	* @brief 객체 선언 시점에 초기화하지 못하는 멤버 변수들을 초기화하는 함수
	* @details 객체 선언 시점에 초기화하지 못하는 멤버 변수들을 초기화하는 함수.
	* 초기화하는 멤버 변수
	* 1. LPCWSTR window_name
	* 2. LPCWSTR szTitle
	* 3. HINSTANCE hInst
	* @param[in] szWindowClass 기본 창 클래스 이름
	* @param[in] szTitle 제목 표시줄 텍스트
	* @param[in] hInst 인스턴스 핸들
	* @author challenjoy01
	*/
	void setup(WCHAR* szWindowClass, WCHAR* szTitle, HINSTANCE hInst);
	/**
	* @brief 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다
	* @details 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다.
	* @param[in] lParam WM_SIZE에서의 lParam == 창 크기 정보
	* @author challenjoy01
	*/
	void resizeUpdate(LPARAM lParam);
};

