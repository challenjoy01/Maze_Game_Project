#include "Enemy.h"


Enemy::Enemy(int standing_block_x, int standing_block_y, int enemy_id)
{
	/// 현재 블록의 논리적 위치 초기화
	this->standing_block_x = standing_block_x;
	this->standing_block_y = standing_block_y;
	this->sub_standing_block_x = standing_block_x;
	this->sub_standing_block_y = standing_block_y;
	
	/// section 초기화
	setSection();

	/// 스텟 초기화
	attack = 30;
	max_hp = 100;
	hp = max_hp;
	def = 0;
	speed_block_ratio = 0.032f; /// 0.32면 대략 프레임당 1칸 정도 0.16 * 블록 변 길이 하면 초당 1칸 정도임
	
	this->enemy_id = enemy_id;
}

void Enemy::resizeUpdate(int block_half_width, int screen_section)
{
	/// 현재 논리적 위치 초기화
	/// 중심 위치 = 블록의 변 길이의 반(== 내접한 원의 반지름) * (블록 위치 * 2 + 1)
	this->logical_position_x = block_half_width * (standing_block_x * 2 + 1);
	this->logical_position_y = block_half_width * (standing_block_y * 2 + 1);

	/// 현재 화면 구역에 있을 경우 물리적 위치 초기화
	if (section == screen_section)
	{
		/// 현재 물리적 위치 초기화
		/// 중심 위치 = 블록의 변 길이의 반(== 내접한 원의 반지름) * ((블록 위치 % (화면에 표시되는 블록 개수)) * 2 + 1)
		this->physical_position_x = block_half_width * ((standing_block_x % VISIBLE_BLOCK_COLS) * 2 + 1);
		this->physical_position_y = block_half_width * ((standing_block_y % VISIBLE_BLOCK_ROWS) * 2 + 1);
	}
	else
	{
		/// 화면 밖일 경우 -999로 설정
		this->physical_position_x = -999;
		this->physical_position_y = -999;
	}

	speed = speed_block_ratio * block_half_width;
}