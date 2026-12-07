#pragma once
#include "LivingEntity.h"
#include "GameDefine.h"
/**
* @file
* @brief 이 게임의 적 클래스를 구현한 헤더 파일.
* @details 이 게임의 적 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 이 게임의 적에 대한 정보와 기능을 구현한 클래스.
* @details 이 게임의 적에 대한 정보와 기능을 구현한 클래스.
* @author challenjoy01
*/
class Enemy : public LivingEntity
{
private:
	int enemy_id = 0;			///< 적 ID
	//wchar_t enemy_name[30];		///< 적 이름
protected:
public:
	int move_back_count = 0; /// 뒤로 움직여야 할 때 사용하는 카운트. 0보다 많을 경우 카운트를 차감하면서 뒤로 움직인다.

	/**
	* @brief 객체 초기 세팅을 맡는 생성자
	* @details 맴버 변수 초기화를 맡습니다.
	* @param[in] standing_block_x 논리적 x좌표
	* @param[in] standing_block_y 논리적 y좌표
	* @param[in] enemy_id 적 아이디
	* @author challenjoy01
	*/
	Enemy(int standing_block_x, int standing_block_y, int enemy_id);
	/**
	* @brief 프레임마다 데이터를 업데이트하는 함수.
	* @details 프레임마다 데이터를 업데이트하는 함수.
	* @author challenjoy01
	*/
	void updateData();
};

