#pragma once
#include <Windows.h>

#define UP 0
#define FRONT 0
#define RIGHT 1 
#define DOWN 2
#define BACK 2
#define LEFT 3
#define CENTER 10

/**
* @file
* @brief 보고 있는 방향과 실제 방향에 대한 처리 담당 클래스를 구현한 헤더 파일.
* @details 보고 있는 방향과 실제 방향에 대한 처리 담당 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 보고 있는 방향과 실제 방향에 대한 처리 담당 클래스.
* @details 보고 있는 방향과 실제 방향에 대한 처리 담당 클래스.
* @note 직관적으로 볼 수 있도록 switch문을 썼지만 더 단순한 함수를 원한다면 연산을 통해 함수를 구성할 수도 있습니다.
* 예 : getBackByLooking를 return (looking_direction + 2) % 4;로 처리할 수도 있습니다.
* @author challenjoy01
*/
class Direction
{
private:
protected:
public:
	/**
	* @brief 보고 있는 방향기준 특정 방향이 화면 기준 어느 방향인지 반환하는 함수.
	* @param[in] looking_direction 현재 보고 있는 방향
	* @param[in] next_direction 다음 방향
	* @return 현재 보고 있는 방향 기준 다음 방향에 대응하는 화면상 방향
	* @author challenjoy01
	*/
	static int getDirectionByLooking(int looking_direction, int next_direction);
	/**
	* @brief 화면상 특정 방향이 보고 있는 방향기준 어느 방향인지 반환하는 함수.
	* @param[in] real_direction 화면 기준 방향
	* @param[in] looking_direction 보고 있는 방향
	* @return 화면상 방향이 보고 있는 방향 기준 어느 방향인지
	* @author challenjoy01
	*/
	static int getLookingByDirection(int real_direction, int looking_direction);
	/**
	* @brief 보고 있는 방향기준 앞쪽이 화면 기준 어느 방향인지 반환하는 함수.
	* @param[in] looking_direction 현재 보고 있는 방향
	* @return 현재 보고 있는 방향에 대응하는 화면상 방향
	* @author challenjoy01
	*/
	static int getFrontByLooking(int looking_direction);
	/**
	* @brief 보고 있는 방향 기준 오른쪽이 화면 기준 어느 방향인지 반환하는 함수.
	* @param[in] looking_direction 현재 보고 있는 방향
	* @return 현재 보고 있는 방향에 대응하는 화면상 방향
	* @author challenjoy01
	*/
	static int getRightByLooking(int looking_direction);
	/**
	* @brief 보고 있는 방향 기준 뒤쪽이 화면 기준 어느 방향인지 반환하는 함수.
	* @param[in] looking_direction 현재 보고 있는 방향
	* @return 현재 보고 있는 방향에 대응하는 화면상 방향
	* @author challenjoy01
	*/
	static int getBackByLooking(int looking_direction);
	/**
	* @brief 보고 있는 방향 기준 왼쪽이 화면 기준 어느 방향인지 반환하는 함수.
	* @param[in] looking_direction 현재 보고 있는 방향
	* @return 현재 보고 있는 방향에 대응하는 화면상 방향
	* @author challenjoy01
	*/
	static int getLeftByLooking(int looking_direction);
	/**
	* @brief 현재 위치 기준 특정 방향의 블록의 좌표를 반환하는 함수.
	* @param[in] standing_point 현재 위치
	* @param[in] direction 방향
	* @return direction_point 현재 위치 기준 특정 방향의 블록의 좌표
	* @author challenjoy01
	*/
	static POINT getPointByDirection(POINT standing_point, int direction);
};

