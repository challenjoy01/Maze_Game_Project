#include "GameItem.h"


GameItem::GameItem(int standing_block_x, int standing_block_y, int item_id, int item_type)
{
	/// 현재 블록의 논리적 위치 초기화
	this->standing_block_x = standing_block_x;
	this->standing_block_y = standing_block_y;

	/// 현재 논리적 위치 초기화
	this->logical_position_x = standing_block_x + 0.5f;
	this->logical_position_y = standing_block_y + 0.5f;

	/// section 초기화
	setSection();

	/// 아이템 ID 초기화
	this->item_id = item_id;

	/// 아이템 종류 초기화
	this->item_type = item_type;
}


int GameItem::getItemType()
{
	return item_type;
}

void GameItem::setItemType(int item_type)
{
	this->item_type = item_type;
}