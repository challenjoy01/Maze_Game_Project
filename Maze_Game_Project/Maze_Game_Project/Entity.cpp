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