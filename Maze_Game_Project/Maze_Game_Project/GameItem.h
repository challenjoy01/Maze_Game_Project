#pragma once
#include "Entity.h"
/**
* @file
* @brief 이 게임의 아이템 클래스를 구현한 헤더 파일.
* @details 이 게임의 아이템 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 이 게임의 아이템에 대한 정보와 기능을 구현한 클래스.
* @details 이 게임의 아이템에 대한 정보와 기능을 구현한 클래스.
* @author challenjoy01
*/
class GameItem : public Entity
{
private:
	int item_id = 0; ///< 이 아이템을 구분하기 위한 ID
	int item_type = 0; ///< 이 아이템이 어떤 아이템인지 나타내는 변수
	bool visible = true; ///< 이 아이템이 보이는 상태인지 나타내는 변수(아마 안쓸듯?)
protected:
public:
	GameItem(int standing_block_x, int standing_block_y, int item_id, int item_type);
	int getItemType();
	void setItemType(int item_type);
};

