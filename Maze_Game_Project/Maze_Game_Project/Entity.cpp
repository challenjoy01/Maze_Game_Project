#include "Entity.h"

float Entity::getLogicalPositionX() { return logical_position_x; }
void Entity::setLogicalPositionX(float logical_position_x) { this->logical_position_x = logical_position_x; }

float Entity::getLogicalPositionY() { return logical_position_y; }
void Entity::setLogicalPositionY(float logical_position_y) { this->logical_position_y = logical_position_y; }



int Entity::getStandingBlockX() { return standing_block_x; }
void Entity::setStandingBlockX(int standing_block_x) { this->standing_block_x = standing_block_x; }

int Entity::getStandingBlockY() { return standing_block_x; }
void Entity::setStandingBlockY(int standing_block_y) { this->standing_block_y = standing_block_y; }



float Entity::getPhysicalPositionX() { return physical_position_x; }
void Entity::setPhysicalPositionX(float physical_position_x) { this->physical_position_x = physical_position_x; }

float Entity::getPhysicalPositionY() { return physical_position_y; }
void Entity::setPhysicalPositionY(float physical_position_y) { this->physical_position_y = physical_position_y; }

int Entity::getSection() { return section; }
void Entity::setSection()
{
	/// section은 블록 위치에 따라
	/// 0, 1, 2
	/// 3, 4, 5
	/// 6, 7, 8
	/// 과 같은 형태임
	
	/// section 계산식
	int section_x_value = standing_block_x / VISIBLE_BLOCK_COLS;
	int section_y_value = standing_block_y / VISIBLE_BLOCK_ROWS;
	section = (MAZE_SIZE / VISIBLE_BLOCK_COLS) * section_y_value + section_x_value;
}

void Entity::resizeUpdate(int block_half_width) {}
void Entity::resizeUpdate(int block_half_width, int screen_section) {}
