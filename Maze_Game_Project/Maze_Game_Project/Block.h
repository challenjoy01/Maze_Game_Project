#pragma once
#include "Direction.h"
#include "GameDefine.h"
#include "Entity.h"

#define BLOCK_TYPE_EMPTY 1
#define BLOCK_TYPE_WALL 2
#define BLOCK_TYPE_END_OF_MAP 3
/**
* @file
* @brief 이 게임의 공간 단위인 블록 클래스를 구현한 헤더 파일.
* @details 이 게임의 공간 단위인 블록 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 이 블록의 주변 블록의 상태에 대한 구조체.
* @details 이 블록의 주변 블록의 상태에 대한 구조체. 상하좌우 블록의 상태와 상하좌우 블록 중 빈 블록의 개수를 저장한다.
* @author challenjoy01
*/
struct NeighborBlockType
{
	int up = BLOCK_TYPE_WALL;		///< 위쪽 블록 Type
	int down = BLOCK_TYPE_WALL;		///< 아래쪽 블록 Type
	int left = BLOCK_TYPE_WALL;		///< 왼쪽 블록 Type
	int right = BLOCK_TYPE_WALL;	///< 오른쪽 블록 Type
	int empty_count = 0;			///< 상하좌우의 빈 블록 개수. 갈림길 여부 판단에 사용 가능하다.
};

/**
* @brief 이 게임의 공간 단위인 블록에 대한 정보와 기능을 구현한 클래스.
* @details 이 게임의 공간 단위인 블록에 대한 정보와 기능을 구현한 클래스. 블록은 상태에 따라 벽 또는 빈 공간이 될 수 있다.
* @author challenjoy01
*/
class Block : public Entity
{
private:
	int block_type = BLOCK_TYPE_WALL; ///< 현재 블록의 상태(빈 칸, 벽 등)
	NeighborBlockType neighbor_type; ///< 상하좌우 블록의 상태를 나타내는 구조체
protected:
public:
	/**
	* @brief 객체 초기 세팅을 맡는 함수
	* @details 아래의 멤버 변수를 초기화합니다.
	* @param[in] standing_block_x 논리적 x좌표
	* @param[in] standing_block_y 논리적 y좌표
	* @author challenjoy01
	*/
	void setBlock(int standing_block_x, int standing_block_y);
	/**
	* @brief 블록 단위 세로 좌표(y값) getter.
	* @return standing_block_y 블록 단위 세로 좌표
	* @author challenjoy01
	*/
	int getStandingBlockY();
	/**
	* @brief 블록 단위 가로 좌표(x값) getter.
	* @return standing_block_x 블록 단위 가로 좌표
	* @author challenjoy01
	*/
	int getStandingBlockX();
	/**
	* @brief 블록 상태 setter.
	* @param[in] type 적용할 블록 타입
	* @author challenjoy01
	*/
	void setBlockType(int type);
	/**
	* @brief 블록 상태 getter.
	* @return block_type 현재 블록의 상태(빈 칸, 벽 등)
	* @author challenjoy01
	*/
	int getBlockType();
	/**
	* @brief 상하좌우의 블록 상태 setter.
	* @details 상하좌우의 블록 상태 setter. 상하좌우 상태를 매개 변수로 받는다. 상하좌우 빈 블록 개수는 자동으로 계산해서 넣는다.
	* 상태가 아니라 0을 넣을 경우 상하좌우 중 해당 블록의 상태를 변경하지 않는다.
	* @param[in] up 위쪽 블록 Type. 0일 경우 변화 없음.
	* @param[in] down 아래쪽 블록 Type. 0일 경우 변화 없음.
	* @param[in] left 왼쪽 블록 Type. 0일 경우 변화 없음.
	* @param[in] right 오른쪽 블록 Type. 0일 경우 변화 없음.
	* @author challenjoy01
	*/
	void setNeighborType(int up, int down, int left, int right);
	/**
	* @brief 상하좌우의 블록 상태 getter.
	* @return neighbor_type 상하좌우 블록의 상태를 나타내는 구조체
	* @author challenjoy01
	*/
	const NeighborBlockType& getNeighborType();
	/**
	* @brief 특정 방향에 있는 이웃 블럭의 타입을 가져오는 함수.
	* @details 특정 방향에 있는 이웃 블럭의 타입을 가져오는 함수.
	* @param[in] direction 지정할 방향
	* @return 지정한 방향에 있는 이웃 블럭의 타입
	* @author challenjoy01
	*/
	int getNeighborTypeByDirection(int direction);
};

