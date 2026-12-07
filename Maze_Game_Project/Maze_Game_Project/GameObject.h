#pragma once
#include <vector>
#include <queue>
#include <stdlib.h>
#include <time.h>
#include <unknwn.h>			// framework.h 내부 #define WIN32_LEAN_AND_MEAN로 인해 gdiplus에 필요한 몇몇 헤더들이 제외되어 직접 넣음 
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")
#include <cmath> /// 절댓값, 제곱 함수 때문에 넣음

#include "Map.h"
#include "Player.h"
#include "Enemy.h"
#include "GameItem.h"

/**
* @file
* @brief 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스를 구현한 헤더 파일.
* @details 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스를 구현한 헤더 파일.
* @author challenjoy01
*/

/**
* @brief 블록이 플레이어와 얼마 만큼의 거리를 가졌는지 나타내는 구조체.
* @details 블록이 플레이어와 얼마 만큼의 거리를 가졌는지 나타내는 구조체.
* @author challenjoy01
*/
struct DistanceMapPoint
{
	int x = 0;
	int y = 0;
	int distance = -1; /// 플레이어와의 거리(벽이거나 거리 측정하지 않았을 경우 -1)
};

/**
* @brief 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스.
* @details 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스.
* @author challenjoy01
*/
class GameObject
{
private:
	/**
	* @brief 미로의 길 중 랜덤으로 오브젝트가 없는 칸을 찾아서 인덱스를 반환하는 함수
	* @details 미로의 길 중 랜덤으로 오브젝트가 없는 칸을 찾아서 인덱스를 반환하는 함수
	* @author challenjoy01
	*/
	int findEmptyBlock();
	/**
	* @brief 초기 창 생성 또는 창 크기 변화 시 블록의 사이즈를 정하는 함수
	* @details 초기 창 생성 또는 창 크기 변화 시 블록의 사이즈를 정하는 함수
	* @param[in] lParam WM_SIZE에서의 lParam == 창 크기 정보
	* @author challenjoy01
	*/
	void resizeBlockWidth(LPARAM lParam);
public:
	//-------------------------------맵 관련 객체들-------------------------------//
	Map map; ///< 맵 객체
	Block* maze_block = nullptr; ///< 맵 배열
	BlockPosition* maze_road = nullptr; ///< 맵 초기 길 위치를 저장한 배열

	//------------------------------맵을 제외한 게임 오브젝트들 객체와 관련 변수들--------------------------//	
	int enemy_count = 3; ///< 적 객체 개수
	int item_count = 5; ///< 아이템 객체 개수

	Player* player = nullptr;	///< 플레이어 객체

	std::vector<Entity*> static_object;				///< 정적 오브젝트 배열(아이템)
	std::vector<LivingEntity*> dynamic_object;		///< 동적 오브젝트 배열(0 - 플레이어, 1 이상 - 적 객체

	DistanceMapPoint distance_map[MAZE_SIZE][MAZE_SIZE]; /// 플레이어로부터의 거리를 나타낸 맵

	int break_block_mode = 0;		/// 블럭 부수기 모드인지를 표시하는 변수 0 - 부수기 모드 아님, 1 - 부수기 모드

	std::vector<int> visited_section; ///< 방문한 section을 표시할 벡터 0 - 방문 안함, 1 - 방문함
	//-------------------------------화면 관련 변수들---------------------------------//
	int screen_section = 0; ///< 화면에 보여질 구역 번호
	int block_half_width = 0; ///< 화면에 보여질 블록의 한 변의 길이의 반

	GameObject();
	~GameObject();
	/**
	* @brief 게임의 객체들을 생성 및 초기화하는 함수
	* @details 게임의 객체들을 생성 및 초기화하는 함수
	* @author challenjoy01
	*/
	void setGameObjects();
	/**
	* @brief 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다
	* @details 창 크기 변화 시 실행해야 하는 함수. 창 크기와 관련된 변수들의 초기화와 재설정을 맡는다.
	* @param[in] lParam WM_SIZE에서의 lParam == 창 크기 정보
	* @author challenjoy01
	*/
	void resizeUpdate(LPARAM lParam);
	/**
	* @brief 블럭 한 변 길이의 반을 반환하는 함수
	* @details 블럭 한 변 길이의 반을 반환하는 함수
	* @return block_half_width 블럭 한 변 길이의 반
	* @author challenjoy01
	*/
	int getBlockHalfWidth();
	/**
	* @brief 화면에 보여져야 하는(플레이어가 위치한) 구역을 반환하는 함수
	* @details 화면에 보여져야 하는(플레이어가 위치한) 구역을 반환하는 함수
	* @retunrn screen_section 화면에 보여져야 하는 구역
	* @author challenjoy01
	*/
	int getScreenSection();
	/**
	* @brief 플레이어가 특정 방향으로 움직일 수 있는지 검사하는 함수
	* @details 플레이어가 특정 방향으로 움직일 수 있는지 검사하는 함수
	* @param[in] move_x x좌표를 움직일 정도
	* @param[in] move_y y좌표를 움직일 정도
	* @retunrn can_move 움직일 수 있는지 여부. 1 - 가능, 나머지 - 불가
	* @author challenjoy01
	*/
	int canMovePlayer(float move_x, float move_y);
	/**
	* @brief 플레이어 움직임을 맡는 함수
	* @details 플레이어 움직임을 맡는 함수
	* @param[in] delta_time 저번 프레임으로부터의 경과 시간(단위 : 초)
	* @author challenjoy01
	*/
	void movePlayer(float delta_time);
	/**
	* @brief 적 움직임을 맡는 함수
	* @details 적 움직임을 맡는 함수
	* @param[in] delta_time 저번 프레임으로부터의 경과 시간(단위 : 초)
	* @author challenjoy01
	*/
	void moveEnemy(float delta_time);
	/**
	* @brief 적이 뒤쪽으로 움직일 때 사용하는 함수
	* @details 적이 뒤쪽으로 움직일 때 사용하는 함수
	* @param[in] delta_time 저번 프레임으로부터의 경과 시간(단위 : 초)
	* @param[in] index 뒤로 움직여야 할 객체의 인덱스
	* @author challenjoy01
	*/
	void moveEnemyBackward(float delta_time, int index);
	/**
	* @brief 프레임마다 데이터를 업데이트하는 함수.
	* @details 프레임마다 데이터를 업데이트하는 함수.
	* @author challenjoy01
	*/
	void updateData();
	/**
	* @brief 플레이어와의 거리를 나타내는 맵을 다시 만드는 함수. 플레이어의 블럭 이동, 블럭 파괴 시 실행해야 한다.
	* @details 플레이어와의 거리를 나타내는 맵을 다시 만드는 함수. 플레이어의 블럭 이동, 블럭 파괴 시 실행해야 한다.
	* @author challenjoy01
	*/
	void findDistance();
	/**
	* @brief 플레이어와 오브젝트의 접촉 이벤트를 처리하는 함수
	* @details 플레이어와 오브젝트의 접촉 이벤트를 처리하는 함수
	* @author challenjoy01
	*/
	void touchEvent();
	/**
	* @brief 플레이어와 적의 접촉 이벤트를 처리하는 함수
	* @details 플레이어와 적의 접촉 이벤트를 처리하는 함수
	* @param[in] index 적의 인덱스
	* @author challenjoy01
	*/
	void playerTouchEnemy(int index);
	/**
	* @brief 플레이어와 아이템의 접촉 이벤트를 처리하는 함수
	* @details 플레이어와 아이템의 접촉 이벤트를 처리하는 함수
	* @param[in] index 아이템의 인덱스
	* @author challenjoy01
	*/
	void playerTouchItem(int index);
	/**
	* @brief 게임 플레이 중 순간이동할 수 있는 인덱스를 반환하는 함수
	* @details 게임 플레이 중 순간이동할 수 있는 인덱스를 반환하는 함수
	* @return teleport_point 순간이동할 수 있는 인덱스
	* @author challenjoy01
	*/
	POINT getRandomTeleportPoint();
	/**
	* @brief 플레이어를 랜덤으로 순간이동하는 함수
	* @details 플레이어를 랜덤으로 순간이동하는 함수
	* @author challenjoy01
	*/
	void playerRandomTeleport();
	/**
	* @brief 블럭 부수기 모드를 바꾸는 함수
	* @details 블럭 부수기 모드를 바꾸는 함수
	* @author challenjoy01
	*/
	void switchBreakBlockMode();
	/**
	* @brief 블럭 부수기 모드를 반환하는 함수
	* @details 블럭 부수기 모드를 반환하는 함수
	* @return break_block_mode 블럭 부수기 모드. 1 - 부수기 모드, 0 - 부수기 모드 아님
	* @author challenjoy01
	*/
	int getBreakBlockMode();
	/**
	* @brief 플레이어가 보고 있는 방향의 블럭을 부수는 함수
	* @details 플레이어가 보고 있는 방향의 블럭을 부수는 함수
	* @author challenjoy01
	*/
	void breakLookingDirectionBlock();
};

