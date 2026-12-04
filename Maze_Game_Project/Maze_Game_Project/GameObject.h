#pragma once
#include <vector>
#include <stdlib.h>
#include <time.h>

#include "Map.h"
#include "Player.h"
#include "Enemy.h"

/**
* @file
* @brief 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스를 구현한 헤더 파일.
* @details 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스.
* @details 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스.
* @author challenjoy01
*/
class GameObject
{
private:
	/**
	* @brief 미로의 길 중 랜덤으로 오브젝트가 없는 칸을 찾아서 인덱스를 반환하는 함수
	* @details 미로의 길 중 랜덤으로 오브젝트가 없는 칸을 찾아서 인덱스를 반환하는 함수
	* @author challenjoy01
	*/
	int findEmptyBlock();
	/**
	* @brief 초기 창 생성 또는 창 크기 변화 시 블록의 사이즈를 정하는 함수
	* @details 초기 창 생성 또는 창 크기 변화 시 블록의 사이즈를 정하는 함수
	* @param[in] lParam WM_SIZE에서의 lParam == 창 크기 정보
	* @author challenjoy01
	*/
	void resizeBlockWidth(LPARAM lParam);
public:
	//-------------------------------맵 관련 객체들-------------------------------//
	Map map; ///< 맵 객체
	Block* maze_block = nullptr; ///< 맵 배열
	BlockPosition* maze_road = nullptr; ///< 맵 초기 길 위치를 저장한 배열

	//------------------------------맵을 제외한 게임 오브젝트들 객체와 관련 변수들--------------------------//	
	int enemy_count = 1; ///< 적 객체 개수

	std::vector<Entity*> static_object;
	std::vector<LivingEntity*> dynamic_object;

	Player* player = nullptr; ///< 플레이어 객체
	//-------------------------------화면 관련 변수들---------------------------------//
	int screen_section = 0; ///< 화면에 보여질 구역 번호
	int block_half_width = 0; ///< 화면에 보여질 블록의 한 변의 길이의 반

	GameObject();
	~GameObject();
	/**
	* @brief 게임의 객체들을 생성 및 초기화하는 함수
	* @details 게임의 객체들을 생성 및 초기화하는 함수
	* @author challenjoy01
	*/
	void setGameObjects();
	/**
	* @brief 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다
	* @details 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다.
	* @param[in] lParam WM_SIZE에서의 lParam == 창 크기 정보
	* @author challenjoy01
	*/
	void resizeUpdate(LPARAM lParam);
	/**
	* @brief 블럭 한 변 길이의 반을 반환하는 함수
	* @details 블럭 한 변 길이의 반을 반환하는 함수
	* @return block_half_width 블럭 한 변 길이의 반
	* @author challenjoy01
	*/
	int getBlockHalfWidth();
	/**
	* @brief 화면에 보여져야 하는(플레이어가 위치한) 구역을 반환하는 함수
	* @details 화면에 보여져야 하는(플레이어가 위치한) 구역을 반환하는 함수
	* @retunrn screen_section 화면에 보여져야 하는 구역
	* @author challenjoy01
	*/
	int getScreenSection();
};

