#include "GameObject.h"
/**
* @file
* @brief 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스를 구현한 소스 파일.
* @details 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스를 구현한 소스 파일.
* @author challenjoy01
*/

GameObject::GameObject()
{
	maze_block = map.getMazeBlock();
}