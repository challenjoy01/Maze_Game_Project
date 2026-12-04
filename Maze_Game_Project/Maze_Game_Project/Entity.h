#pragma once
#include "GameDefine.h"

/**
* @file
* @brief 게임 맵 상의 모든 객체들의 공통 부모 클래스를 구현한 헤더 파일.
* @details 게임 맵 상의 모든 객체들의 공통 부모 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 게임 맵 상의 모든 객체들의 공통 부모 클래스.
* @details 게임 맵 상의 모든 객체들의 공통 부모 클래스.
* @author challenjoy01
*/
class Entity
{
private:
protected:
	//-------------------------------위치, 방향 관련 변수-----------------------------//
	float logical_position_x = 0;		///< 중심의 논리적 x 위치(블록 단위 위치)
	float logical_position_y = 0;		///< 중심의 논리적 y 위치(블록 단위 위치)
	int standing_block_x = 0;			///< 현재 위치한 블록 중심의 논리적 x 위치(맵 블록 배열상 위치 x좌표)
	int standing_block_y = 0;			///< 현재 위치한 블록 중심의 논리적 y 위치(맵 블록 배열상 위치 y좌표)
	float physical_position_x = 0;		///< 중심의 물리적 x 위치(화면상 x px좌표) 화면 밖일 경우 -999(고정 위치 객체는 실제 물리적 위치여도 괜찮을듯)
	float physical_position_y = 0;		///< 중심의 물리적 y 위치(화면상 y px좌표) 화면 밖일 경우 -999(고정 위치 객체는 실제 물리적 위치여도 괜찮을듯)

	int section = 0; ///< 이 객체가 현재 위치한 구역. 맵을 (화면에 보이는 크기) * section으로 나눈 구역 중 어디에 위치해 있는지 나타내는 변수
public:
	/**
	* @brief 중심의 논리적 x 위치 getter.
	* @return logical_position_x 중심의 논리적 x 위치
	* @author challenjoy01
	*/
	float getLogicalPositionX();
	/**
	* @brief 중심의 논리적 x 위치 setter.
	* @param[in] logical_position_x 중심의 논리적 x 위치
	* @author challenjoy01
	*/
	void setLogicalPositionX(float logical_position_x);
	/**
	* @brief 중심의 논리적 y 위치 getter.
	* @return logical_position_x 중심의 논리적 y 위치
	* @author challenjoy01
	*/
	float getLogicalPositionY();
	/**
	* @brief 중심의 논리적 y 위치 setter.
	* @param[in] logical_position_x 중심의 논리적 y 위치
	* @author challenjoy01
	*/
	void setLogicalPositionY(float logical_position_y);
	/**
	* @brief 현재 위치한 블록 중심의 논리적 x 위치(맵 블록 배열상 위치 x좌표) getter.
	* @return standing_block_x 현재 위치한 블록 중심의 논리적 x 위치(맵 블록 배열상 위치 x좌표)
	* @author challenjoy01
	*/
	int getStandingBlockX();
	/**
	* @brief 현재 위치한 블록 중심의 논리적 x 위치(맵 블록 배열상 위치 x좌표) setter.
	* @param[in] standing_block_x 현재 위치한 블록 중심의 논리적 x 위치(맵 블록 배열상 위치 x좌표)
	* @author challenjoy01
	*/
	void setStandingBlockX(int standing_block_x);
	/**
	* @brief 현재 위치한 블록 중심의 논리적 y 위치(맵 블록 배열상 위치 y좌표) getter.
	* @return standing_block_y 현재 위치한 블록 중심의 논리적 y 위치(맵 블록 배열상 위치 y좌표)
	* @author challenjoy01
	*/
	int getStandingBlockY();
	/**
	* @brief 현재 위치한 블록 중심의 논리적 y 위치(맵 블록 배열상 위치 y좌표) setter.
	* @param[in] standing_block_y 현재 위치한 블록 중심의 논리적 y 위치(맵 블록 배열상 위치 y좌표)
	* @author challenjoy01
	*/
	void setStandingBlockY(int standing_block_y);
	/**
	* @brief 중심의 물리적 x 위치(화면상 x좌표) getter.
	* @return physical_position_x 중심의 물리적 x 위치(화면상 x좌표) 화면 밖일 경우 -999
	* @author challenjoy01
	*/
	float getPhysicalPositionX();
	/**
	* @brief 중심의 물리적 x 위치(화면상 x좌표) setter.
	* @param[in] physical_position_x 중심의 물리적 x 위치(화면상 x좌표) 화면 밖일 경우 -999
	* @author challenjoy01
	*/
	void setPhysicalPositionX(float physical_position_x);
	/**
	* @brief 중심의 물리적 y 위치(화면상 y좌표) getter.
	* @return physical_position_y 중심의 물리적 y 위치(화면상 y좌표) 화면 밖일 경우 -999
	* @author challenjoy01
	*/
	float getPhysicalPositionY();
	/**
	* @brief 중심의 물리적 y 위치(화면상 y좌표) setter.
	* @param[in] physical_position_y 중심의 물리적 y 위치(화면상 y좌표) 화면 밖일 경우 -999
	* @author challenjoy01
	*/
	void setPhysicalPositionY(float physical_position_y);
	/**
	* @brief 현재 위치한 구역 getter.
	* @return sectione 현재 위치한 구역
	* @author challenjoy01
	*/
	int getSection();
	/**
	* @brief 현재 위치한 구역 setter. 현재 위치한 블록 위치가 바뀔 때마다 실행해야 한다.
	* @param[in] sectione 현재 위치한 구역
	* @author challenjoy01
	*/
	void setSection();
	/**
	* @brief 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다
	* @details 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다.
	* @param[in] block_half_width 블록의 한 변 길이의 반
	* @author challenjoy01
	*/
	virtual void resizeUpdate(int block_half_width);
	/**
	* @brief 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다
	* @details 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다.
	* @param[in] block_half_width 블록의 한 변 길이의 반
	* @param[in] screen_section 현재 화면에 나오는 맵 구역
	* @author challenjoy01
	*/
	virtual void resizeUpdate(int block_half_width, int screen_section);
};

