#pragma once
#include "LivingEntity.h"
#include "GameDefine.h"

/**
* @file
* @brief 플레이어 클래스를 구현한 헤더 파일.
* @details 플레이어 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 플레이어 정보와 기능들을 구현한 클래스.
* @details 플레이어 정보와 기능들을 구현한 클래스.
* @author challenjoy01
*/
class Player : public LivingEntity
{
private:
	

	//------------------------------스킬 보유량----------------------------------//
	int skill_count_break_block = 1;		/// 벽 부수기 스킬 보유 개수
	int skill_count_random_teleport = 1;	/// 랜덤 텔레포트 스킬 보유 개수
	//-------------------------------위치, 방향 관련 변수-----------------------------//

	//---------------------------------외형 관련 변수-------------------------------//
protected:
public:
	/**
	* @brief 객체 초기 세팅을 맡는 생성자
	* @details 맴버 변수 초기화를 맡습니다.
	* @param[in] standing_block_x 논리적 x좌표
	* @param[in] standing_block_y 논리적 y좌표
	* @author challenjoy01
	*/
	Player(int standing_block_x, int standing_block_y);
	/**
	* @brief 프레임마다 데이터를 업데이트하는 함수.
	* @details 프레임마다 데이터를 업데이트하는 함수.
	* @author challenjoy01
	*/
	void updateData();
	int getSkillCountBreakBlock();
	void setSkillCountBreakBlock(int skill_count_break_block);
	int getSkillCountRandomTeleport();
	void setSkillCountRandomTeleport(int skill_count_random_teleport);
};

