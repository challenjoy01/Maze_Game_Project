#pragma once
#include <stdlib.h>
#include <time.h>
#include <Windows.h>
#include "Block.h"
#include "Direction.h"
#include "GameDefine.h"

#define DEFAULT_NEXT_DIRECTION_RATE_FRONT 80 ///< 다음 칸이 앞쪽 칸일 기본 확률
#define MIN_NEXT_DIRECTION_RATE_FRONT 10 ///< 다음 칸이 앞쪽 칸일 최소 확률
#define DROP_NEXT_DIRECTION_RATE_FRONT 10 ///< 연속으로 앞으로 이동했을 때 감소시킬 앞 칸으로 이동할 확률
#define MAZE_ROAD_COUNT 450 ///< 미로의 길 칸 개수



/**
* @file
* @brief 맵 클래스를 구현한 헤더 파일.
* @details 맵 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 블록의 좌표 정보를 저장하기 위한 구조체.
* @details 블록의 좌표 정보를 저장하기 위한 구조체.
* @author challenjoy01
*/
struct BlockPosition
{
	int x = 0;
	int y = 0;
	int moved_direction = 0; ///< 저번 블록에서 이번 블록으로 이동한 방향 == 보고 있는 방향
};

/**
* @brief 맵 정보와 기능을 구현한 클래스.
* @details 맵 정보와 기능을 구현한 클래스.
* @author challenjoy01
*/
class Map
{
private:
	int empty_block_count = MAZE_ROAD_COUNT; ///< 맵 내에 존재하는 빈 칸의 개수
	float block_ratio = 0.1f; ///< 화면 높이 대비 블록 하나가 차지하는 비율.
	Block maze_block[MAZE_SIZE][MAZE_SIZE]; ///< 미로를 구성하는 칸들을 모아 놓은 배열


	//-------------------------------------미로 생성을 위한 변수--------------------------------//
	int standing_x = 0; ///< 현재 서 있는 x위치
	int standing_y = 0; ///< 현재 서 있는 y위치
	int standing_maze_road = 0; ///< 현재 서 있는 maze_road 배열 인덱스
	int looking_direction = DOWN; ///< 현재 보고 있는 방향
	int next_direction_rate_front = DEFAULT_NEXT_DIRECTION_RATE_FRONT; ///< 다음 칸이 앞쪽 칸일 확률.
	int road_count = 0; ///< 미로의 길 블록 길이를 저장하는 함수(비정상 종료시 배열 길이와 정상 저장된 값의 길이가 다를 수 있음)
	BlockPosition maze_road[MAZE_ROAD_COUNT]; ///< 미로의 길 블록 위치를 저장하는 배열

protected:
public:
	Map();
	void makeMaze();
	/**
	* @brief 맵 초기화 시 한 칸의 길을 만드는 함수.
	* @details 맵 초기화 시 한 칸의 길을 만드는 함수. 내부 구조는 아래와 같다.
	* 1. 정해진 확률에 따라 앞쪽, 오른쪽, 왼쪽으로 이동할 수 있는지 검사. 못 가는 방향이라면 다시 탐색
	* 2-1. 탐색 성공 시 다음 이동 확률을 조정, 이동한 칸을 빈 칸으로 만들고 주변 칸들에 변경 사실을 저장, 이동 방향을 저장, 이동한 좌표 정보를 저장
	* 2-2. 모든 방향 탐색 실패 시 현재 칸 위치를 전 칸으로 이동, 보고 있는 방향을 전 칸에서 보던 방향으로 변경, 탐색 실패한 방향이 어디였는지 반환
	* @param[in] road_index 이번에 만들 길이 몇 변째 길 블록인지를 나타내는 변수
	* @return 이동 상태. 1 - 이동 성공, else - 이동 실패(0 == FRONT, -1 == RIGHT, -2 == BACK, -3 == LEFT, -4 == 더 이상 탐색 불가능)
	* @author challenjoy01
	*/
	int makeMazeRoad(int road_index, int movable_front, int movable_right, int movable_left);
	/**
	* @brief 맵 초기화 시 한 칸의 길을 만들 때 이동할 수 있는지 여부를 판단하는 함수.
	* @details 맵 초기화 시 한 칸의 길을 만들 때 이동할 수 있는지 여부를 판단하는 함수.
	* @param[in] next_direction 다음 블록의 방향
	* @return 이동 가능 여부. 1 - 이동 가능, else - 이동 불가
	* @author challenjoy01
	*/
	int canMove(int next_direction);
	/**
	* @brief 현재 위치에서 보고 있는 방향 기준 특정 방향의 블록이 무엇인지 반환하는 함수.
	* @details 현재 위치에서 보고 있는 방향 기준 특정 방향의 블록이 무엇인지 반환하는 함수.
	* @param[in] standing_block_x 현재 위치 블록의 논리적 x좌표
	* @param[in] standing_block_y 현재 위치 블록의 논리적 y좌표
	* @param[in] looking_direction 현재 보고 있는 방향
	* @param[in] next_direction 다음 블록의 방향
	* @return 다음 방향에 위치한 Block 객체의 포인터. 다음 방향이 맵을 벗어난 위치일 경우 nullptr을 반환 
	* @author challenjoy01
	*/
	Block* getBlockPointerByDirection(int standing_block_x, int standing_block_y, int looking_direction, int next_direction);
	/**
	* @brief 특정 위치의 블럭의 타입 변경을 주변 블럭에도 적용하는 함수.
	* @details 특정 위치의 블럭의 타입 변경을 주변 블럭에도 적용하는 함수.
	* @param[in] standing_block_x 타입이 변경된 블록의 논리적 x좌표
	* @param[in] standing_block_y 타입이 변경된 블록의 논리적 y좌표
	* @param[in] type 바뀐 타입
	* @author challenjoy01
	*/
	void setSurroundingNeighborTypes(int standing_block_x, int standing_block_y, int type);
	Block* getMazeBlock();
	BlockPosition* getMazeRoad();
	int getRoadCount();
};

