#include "LivingEntity.h"


int LivingEntity::getIsAlive() { return isAlive; }
void LivingEntity::setIsAlive(int isAlive) { this->isAlive = isAlive; }



int LivingEntity::getAttack() { return attack; }
void LivingEntity::setAttack(int attack) { this->attack = attack; }

int LivingEntity::getHp() { return hp; }
void LivingEntity::setHp(int hp) 
{
	/// 최대 hp를 넘지 않도록 제한
	/// 0이하로 떨어지지 않도록 제한
	if (hp > max_hp)
	{
		this->hp = max_hp;
	}
	else if (hp < 0)
	{
		this->hp = 0;
	}
	else
	{
		this->hp = hp;
	}
}
int LivingEntity::getMaxHp() { return max_hp; }
void LivingEntity::setMaxHp(int max_hp) { this->max_hp = max_hp; }

int LivingEntity::getDef() { return def; }
void LivingEntity::setDef(int def) { this->def = def; }

float LivingEntity::getSpeed() { return speed; }
void LivingEntity::setSpeed(float speed) { this->speed = speed; }



int LivingEntity::getLookingDirection() { return looking_direction; }
void LivingEntity::setLookingDirection(int looking_direction) { this->looking_direction = looking_direction; }

int LivingEntity::getSubStandingBlockDirection() { return sub_standing_block_direction; }
void LivingEntity::setSubStandingBlockDirection(int sub_standing_block_direction) { this->sub_standing_block_direction = sub_standing_block_direction; }

int LivingEntity::getSubStandingBlockX() { return sub_standing_block_x; }
void LivingEntity::setSubStandingBlockX(int sub_standing_block_x) { this->sub_standing_block_x = sub_standing_block_x; }

int LivingEntity::getSubStandingBlockY() { return sub_standing_block_y; }
void LivingEntity::setSubStandingBlockY(int sub_standing_block_y) { this->sub_standing_block_y = sub_standing_block_y; }