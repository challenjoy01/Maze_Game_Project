#pragma once
#include "Entity.h"
#include "Direction.h"

/**
* @file
* @brief 게임 맵 상의 살아있는 모든 객체들의 공통 부모 클래스를 구현한 헤더 파일.
* @details 게임 맵 상의 살아있는 모든 객체들의 공통 부모 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 게임 맵 상의 살아있는 모든 객체들의 공통 부모 클래스.
* @details 게임 맵 상의 살아있는 모든 객체들의 공통 부모 클래스.
* @author challenjoy01
*/
class LivingEntity : public Entity
{
private:
protected:
	//-------------------------------상태 변수----------------------------------//
	int isAlive = 1;	///< 객체가 살아있는 상태인지 구분하는 변수. 1 - 살아있음, 0 - 죽어있음

	//-------------------------------능력치----------------------------------//
	int attack = 0;					///< 공격력
	int max_hp = 0;					///< 최대 체력
	int hp = 0;						///< 현재 체력
	int def = 0;					///< 방어력
	float speed_block_ratio = 0;	///< 블록 대비 속도 비율(프레임당 움직이는 거리가 블럭의 변 길이에 비해 몇 퍼센트일지) 이거 이제 안씀
	float speed = 0;				///< 속도(실제로 프레임당 움직이는 거리 = 블록 변 길이 * speed)

	//-------------------------------위치, 방향 관련 변수-----------------------------//
	int looking_direction = DOWN;					///< 이 객체가 보고 있는 방향
	int sub_standing_block_direction = CENTER;	///< 걸쳐 있는 블록의 방향
	int sub_standing_block_x = 0;				///< 걸쳐 있는 블록의 중심의 논리적 x 위치(맵 블록 배열상 위치 x좌표)
	int sub_standing_block_y = 0;				///< 걸쳐 있는 블록의 중심의 논리적 y 위치(맵 블록 배열상 위치 y좌표)
public:
	/**
	* @brief 객체가 살아있는 상태인지 구분하는 변수(1 - 살아있음, 0 - 죽어있음) getter.
	* @return isAlive 객체가 살아있는 상태인지 구분하는 변수. 1 - 살아있음, 0 - 죽어있음
	* @author challenjoy01
	*/
	int getIsAlive();
	/**
	* @brief 객체가 살아있는 상태인지 구분하는 변수(1 - 살아있음, 0 - 죽어있음) setter.
	* @param[in] isAlive 객체가 살아있는 상태인지 구분하는 변수. 1 - 살아있음, 0 - 죽어있음
	* @author challenjoy01
	*/
	void setIsAlive(int isAlive);

	/**
	* @brief 공격력 getter.
	* @return attack 공격력
	* @author challenjoy01
	*/
	int getAttack();
	/**
	* @brief 공격력 setter.
	* @param[in] attack 공격력
	* @author challenjoy01
	*/
	void setAttack(int attack);

	/**
	* @brief 현재 체력 getter.
	* @return hp 현재 체력
	* @author challenjoy01
	*/
	int getHp();
	/**
	* @brief 현재 체력 setter.
	* @param[in] hp 현재 체력
	* @author challenjoy01
	*/
	void setHp(int hp);
	/**
	* @brief 최대 체력 getter.
	* @return max_hp 최대 체력
	* @author challenjoy01
	*/
	int getMaxHp();
	/**
	* @brief 최대 체력 setter.
	* @param[in] max_hp 최대 체력
	* @author challenjoy01
	*/
	void setMaxHp(int max_hp);

	/**
	* @brief 방어력 getter.
	* @return def 방어력
	* @author challenjoy01
	*/
	int getDef();
	/**
	* @brief 방어력 setter.
	* @param[in] def 방어력
	* @author challenjoy01
	*/
	void setDef(int def);

	/**
	* @brief 속도 getter.
	* @return speed 속도
	* @author challenjoy01
	*/
	float getSpeed();
	/**
	* @brief 속도 setter.
	* @param[in] speed 속도
	* @author challenjoy01
	*/
	void setSpeed(float speed);

	/**
	* @brief 이 객체가 보고 있는 방향 getter.
	* @return looking_direction 이 객체가 보고 있는 방향
	* @author challenjoy01
	*/
	int getLookingDirection();
	/**
	* @brief 이 객체가 보고 있는 방향 setter.
	* @param[in] looking_direction 이 객체가 보고 있는 방향
	* @author challenjoy01
	*/
	void setLookingDirection(int looking_direction);
	/**
	* @brief 걸쳐 있는 블록의 방향 getter.
	* @return sub_standing_block_direction 걸쳐 있는 블록의 방향
	* @author challenjoy01
	*/
	int getSubStandingBlockDirection();
	/**
	* @brief 걸쳐 있는 블록의 방향 setter.
	* @param[in] sub_standing_block_direction 걸쳐 있는 블록의 방향
	* @author challenjoy01
	*/
	void setSubStandingBlockDirection(int sub_standing_block_direction);

	/**
	* @brief 걸쳐 있는 블록의 중심의 논리적 x 위치(맵 블록 배열상 위치 x좌표) getter.
	* @return sub_standing_block_x 걸쳐 있는 블록의 중심의 논리적 x 위치(맵 블록 배열상 위치 x좌표)
	* @author challenjoy01
	*/
	int getSubStandingBlockX();
	/**
	* @brief 걸쳐 있는 블록의 중심의 논리적 x 위치(맵 블록 배열상 위치 x좌표) setter.
	* @param[in] sub_standing_block_x 걸쳐 있는 블록의 중심의 논리적 x 위치(맵 블록 배열상 위치 x좌표)
	* @author challenjoy01
	*/
	void setSubStandingBlockX(int sub_standing_block_x);

	/**
	* @brief 걸쳐 있는 블록의 중심의 논리적 y 위치(맵 블록 배열상 위치 y좌표) getter.
	* @return sub_standing_block_y 걸쳐 있는 블록의 중심의 논리적 y 위치(맵 블록 배열상 위치 y좌표)
	* @author challenjoy01
	*/
	int getSubStandingBlockY();
	/**
	* @brief 걸쳐 있는 블록의 중심의 논리적 y 위치(맵 블록 배열상 위치 y좌표) setter.
	* @param[in] sub_standing_block_y 걸쳐 있는 블록의 중심의 논리적 y 위치(맵 블록 배열상 위치 y좌표)
	* @author challenjoy01
	*/
	void setSubStandingBlockY(int sub_standing_block_y);
};

