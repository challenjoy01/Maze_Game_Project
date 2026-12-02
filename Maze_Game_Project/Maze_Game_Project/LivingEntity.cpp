#include "LivingEntity.h"

int LivingEntity::getAttack() { return attack; }
void LivingEntity::setAttack(int attack) { this->attack = attack; }

int LivingEntity::getHp() { return hp; }
void LivingEntity::setHp(int hp) { this->hp = hp; }

int LivingEntity::getDef() { return def; }
void LivingEntity::setDef(int def) { this->def = def; }

float LivingEntity::getSpeed() { return speed; }
void LivingEntity::setSpeed(float speed) { this->speed = speed; }

int LivingEntity::getLookingDirection() { return looking_direction; }
void LivingEntity::setLookingDirection(int looking_direction) { this->looking_direction = looking_direction; }

int LivingEntity::getSubStandingBlockX() { return sub_standing_block_x; }
void LivingEntity::setSubStandingBlockX(int sub_standing_block_x) { this->sub_standing_block_x = sub_standing_block_x; }

int LivingEntity::getSubStandingBlockY() { return sub_standing_block_y; }
void LivingEntity::setSubStandingBlockY(int sub_standing_block_y) { this->sub_standing_block_y = sub_standing_block_y; }