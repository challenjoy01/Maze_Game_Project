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
	wchar_t enemy_name[30];		///< 적 이름
protected:
public:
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
	* @brief 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다
	* @details 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다.
	* position 변수들과 speed 변수를 초기화, 재설정한다.
	* @param[in] block_half_width 블록의 한 변 길이의 반
	* @param[in] screen_section 현재 화면에 나오는 맵 구역
	* @author challenjoy01
	*/
	void resizeUpdate(int block_half_width, int screen_section);
};

