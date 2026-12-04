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
	GameObject game_obj;
	//------------------------------------자식 창 객체-----------------------------------------//
	MapWindow map_window{&game_obj}; ///< 지도를 표시하는 창 객체
	StatusWindow status_window; ///< 상태와 능력치 등 정보를 표시하는 하단 창 객체

	//-----------------------------------메인 창 멤버 변수들------------------------------------//
	LPCWSTR szTitle = nullptr; ///< 제목 표시줄 텍스트.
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
	MainWindow();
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

