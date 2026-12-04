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

	//-------------------------------위치, 방향 관련 변수-----------------------------//

	//---------------------------------외형 관련 변수-------------------------------//
protected:
public:
	/**
	* @brief 객체 초기 세팅을 맡는 생성자
	* @details 맴버 변수 초기화를 맡습니다. 블록 위치는 초기화하지만, 좌표, speed는 초기화하지 않기 때문에 반드시 resizeUpdate으로 초기화 해야합니다.
	* @param[in] standing_block_x 논리적 x좌표
	* @param[in] standing_block_y 논리적 y좌표
	* @author challenjoy01
	*/
	Player(int standing_block_x, int standing_block_y);
	/**
	* @brief 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다
	* @details 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다.
	* position 변수들과 speed 변수를 초기화, 재설정한다.
	* @param[in] block_half_width 블록의 한 변 길이의 반
	* @author challenjoy01
	*/
	void resizeUpdate(int block_half_width) override;
};

