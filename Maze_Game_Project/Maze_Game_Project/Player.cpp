#include "Player.h"


Player::Player(int standing_block_x, int standing_block_y)
{
	/// 현재 블록의 논리적 위치 초기화
	this->standing_block_x = standing_block_x;
	this->standing_block_y = standing_block_y;
	this->sub_standing_block_x = standing_block_x;
	this->sub_standing_block_y = standing_block_y;

	/// 현재 논리적 위치 세팅
	this->logical_position_x = standing_block_x + 0.5f;
	this->logical_position_y = standing_block_y + 0.5f;


	/// section 초기화
	setSection();

	/// 스텟 초기화
	attack = 10;
	max_hp = 100;
	hp = max_hp;
	def = 0;
	speed = 2.0f; /// 초당 속도
}


void Player::updateData()
{
	/// 서 있는 블록 위치 갱신
	standing_block_x = (int)logical_position_x;
	standing_block_y = (int)logical_position_y;

	/// 겹쳐 서 있는 블록 X 위치 갱신
	if (logical_position_x > standing_block_x + 0.5f)
	{
		sub_standing_block_direction = RIGHT;
		sub_standing_block_x = standing_block_x + 1;
	}
	else if (logical_position_x < standing_block_x + 0.5f)
	{
		sub_standing_block_direction = LEFT;
		sub_standing_block_x = standing_block_x + 1;
	}
	else
	{
		sub_standing_block_x = standing_block_x;
	}

	/// 겹쳐 서 있는 블록 Y 위치 갱신
	if (logical_position_y > standing_block_y + 0.5f)
	{
		sub_standing_block_direction = DOWN;
		sub_standing_block_y = standing_block_y + 1;
	}
	else if (logical_position_y < standing_block_y + 0.5f)
	{
		sub_standing_block_direction = UP;
		sub_standing_block_y = standing_block_y + 1;
	}
	else
	{
		sub_standing_block_y = standing_block_y;
	}

	if (standing_block_x == sub_standing_block_x && standing_block_y == sub_standing_block_y)
	{
		sub_standing_block_direction = CENTER;
	}

	setSection();

	if (hp <= 0)
	{
		isAlive = 0;
	}
}

int Player::getSkillCountBreakBlock()
{
	return skill_count_break_block;
}
void Player::setSkillCountBreakBlock(int skill_count_break_block)
{
	this->skill_count_break_block = skill_count_break_block;
}
int Player::getSkillCountRandomTeleport()
{
	return skill_count_random_teleport;
}
void Player::setSkillCountRandomTeleport(int skill_count_random_teleport)
{
	this->skill_count_random_teleport = skill_count_random_teleport;
}