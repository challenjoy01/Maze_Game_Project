#pragma once
#include "Map.h"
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
public:
	Map map; ///< 맵 객체
	Block* maze_block = nullptr; ///< 맵 배열

	GameObject();
};

