#include "GameObject.h"
/**
* @file
* @brief 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스를 구현한 소스 파일.
* @details 이 게임에서 사용할 객체들을 모아 놓고 관리하는 클래스를 구현한 소스 파일.
* @author challenjoy01
*/

GameObject::GameObject()
{
	setGameObjects();
}

GameObject::~GameObject()
{
	for (int index = 0; index < dynamic_object.size(); index++)
	{
		delete dynamic_object[index];
		dynamic_object[index] = nullptr;
	}
	
	for (int index = 0; index < static_object.size(); index++)
	{
		delete static_object[index];
		static_object[index] = nullptr;
	}
}

void GameObject::setGameObjects()
{
	int temp_index = 0; /// 랜덤으로 불러온 인덱스를 임시 보관할 변수
	/// 미로 생성
	map.makeMaze();
	///이 객체의 맴버 변수에 초기 미로 배열, 길 배열 저장
	maze_block = map.getMazeBlock();
	maze_road = map.getMazeRoad();
	if (map.getRoadCount() != MAZE_ROAD_COUNT)
	{
		wchar_t buffer[128]; // 문자열을 담을 버퍼

		wsprintf(buffer, L"%d %d", MAZE_ROAD_COUNT, map.getRoadCount());
		MessageBox(NULL, buffer, L"", MB_OK);
	}
	temp_index = findEmptyBlock();
	player = new Player(maze_road[temp_index].x, maze_road[temp_index].y);
	/// 부모 포인터 배열에 업캐스팅해서 저장
	dynamic_object.push_back(player);

	/// 화면 구역을 플레이어 구역으로 지정
	screen_section = player->getSection();

	for (int enemy_id = 100; enemy_id < 100 + enemy_count; enemy_id++)
	{
		temp_index = findEmptyBlock();
		dynamic_object.push_back(new Enemy(maze_road[temp_index].x, maze_road[temp_index].y, enemy_id));
	}
}

int GameObject::findEmptyBlock()
{
	int empty_index = 0; /// 길 중 비어있는지 검사할 인덱스
	int empty_flag = 1; /// 블록이 비어 있는지 확인할 플래그 1 - 비어 있음 0 - 안 비어 있음
	int count = 0;
	do
	{
		count++;
		/// 비어있다고 가정
		empty_flag = 1;
		/// 길 길이 내의 범위에서 랜덤 수 뽑기
		empty_index = rand() % map.getRoadCount();

		for (int i = 0; i < dynamic_object.size(); i++)
		{
			/// 뽑은 위치에 서 있을 경우
			if (dynamic_object[i]->getStandingBlockX() == maze_road[empty_index].x &&
				dynamic_object[i]->getStandingBlockY() == maze_road[empty_index].y)
			{
				/// 안비어있다고 표시
				empty_flag = 0;
			}

			/// 뽑은 위치에 걸쳐져 서있을 경우
			if (dynamic_object[i]->getSubStandingBlockX() == maze_road[empty_index].x &&
				dynamic_object[i]->getSubStandingBlockY() == maze_road[empty_index].y)
			{
				/// 안비어있다고 표시
				empty_flag = 0;
			}
		}

		for (int i = 0; i < static_object.size(); i++)
		{
			/// 뽑은 위치에 서 있을 경우
			if (static_object[i]->getStandingBlockX() == maze_road[empty_index].x &&
				static_object[i]->getStandingBlockY() == maze_road[empty_index].y)
			{
				/// 안비어있다고 표시
				empty_flag = 0;
			}
		}

		// 혹시 몰라 넣은 무한루프 방지 코드
		if (count == MAZE_ROAD_COUNT)
		{
			break;
		}
		/// 비어 있을 경우 다시
	} while(empty_flag == 0);

	return empty_index;
}

void GameObject::resizeUpdate(LPARAM lParam)
{
	int client_width = LOWORD(lParam);
	int client_height = HIWORD(lParam);
	/// 하단 창이 차지하는 비율을 빼고 높이를 계산
	client_height = client_height * (1 - 0.1f);

	/// 블록 크기 재조정
	/// 가로 / 칸수의 길이가 세로 / 칸수의 길이보다 크거나 같을 경우
	if (client_width / VISIBLE_BLOCK_COLS >= client_height / VISIBLE_BLOCK_ROWS)
	{
		block_half_width = client_height / VISIBLE_BLOCK_ROWS / 2;
	}
	else
	{
		block_half_width = client_width / VISIBLE_BLOCK_COLS / 2;
	}

	/// 각종 객체 재조정 - 이제 안쓰는데 혹시 몰라서
	/*player->resizeUpdate(block_half_width);
	for (int index = 1; index < dynamic_object.size(); index++)
	{
		Enemy* enemy_to_resize = static_cast<Enemy*>(dynamic_object[index]);
		enemy_to_resize->resizeUpdate(block_half_width, screen_section);
	}*/
}

int GameObject::getBlockHalfWidth()
{
	return block_half_width;
}


int GameObject::getScreenSection()
{
	return screen_section;
}

int GameObject::canMovePlayer(float move_x, float move_y)
{
	/// 움직일 수 있는지 나타내는 플래그. 1 - 가능, 나머지 - 불가능
	int can_move = 1;
	/*
	/// 현재 서 있는 위치 기준 검사하려는 방향의 블록 타입을 저장하는 변수
	int standing_block_direction_type = BLOCK_TYPE_EMPTY;
	/// 걸쳐 서 있는 위치 기준 검사하려는 방향의 블록 타입을 저장하는 변수
	//int sub_standing_block_direction_type = BLOCK_TYPE_EMPTY;

	int standing_x = player->getStandingBlockX();
	int standing_y = player->getStandingBlockY();
	int sub_standing_x = player->getSubStandingBlockX();
	int sub_standing_y = player->getSubStandingBlockY();
	int sub_standing_direction = player->getSubStandingBlockDirection();
	/// 현재 서 있는 블록 기준 움직일 수 없는 방향 검사
	NeighborBlockType standing_block_neighbor = maze_block[standing_x * MAZE_SIZE + standing_y].getNeighborType();
	*/

	/// 플레이어 RECT 영역
	Gdiplus::RectF player_rectF(
		player->getLogicalPositionX() + move_x - 0.5f,
		player->getLogicalPositionY() + move_y - 0.5f,
		1.0f,
		1.0f
	);

	/// 플레이어의 standing_block 주변 8칸을 순회
	for (int index_add_y = -1; index_add_y <= 1; index_add_y++)
	{
		for (int index_add_x = -1; index_add_x <= 1; index_add_x++)
		{
			int index_x = player->getStandingBlockX() + index_add_x;
			int index_y = player->getStandingBlockY() + index_add_y;
			/// 해당 인덱스가 빈 칸이 아닐 경우 겹침 검사
			if (maze_block[index_x * MAZE_SIZE + index_y].getBlockType() != BLOCK_TYPE_EMPTY)
			{
				int block_x = maze_block[index_x * MAZE_SIZE + index_y].getStandingBlockX();
				int block_y = maze_block[index_x * MAZE_SIZE + index_y].getStandingBlockY();
				Gdiplus::RectF wall_rectF(
					block_x,
					block_y,
					1.0f,
					1.0f
				);

				/// 겹친다면 플래그를 이동 불가로 전환
				if (player_rectF.IntersectsWith(wall_rectF))
				{
					can_move = 0;
				}
			}// if
		}// for
	}// for

	return can_move;
}


void GameObject::movePlayer(float delta_time)
{
	float x = player->getLogicalPositionX();
	float y = player->getLogicalPositionY();
	float speed = player->getSpeed();
	NeighborBlockType standing_block_neighbor = maze_block[player->getStandingBlockX() * MAZE_SIZE + player->getStandingBlockY()].getNeighborType();

	float move_x = 0; /// 움직일 x좌표값
	float move_y = 0; /// 움직일 y좌표값

	/// 플레이어 움직임 처리. else if로 중복 입력 방지
	/// 뚫려 있는 방향인데 현재 위치가 블럭의 중앙이 아닐 경우에는 블럭 중앙으로 이동
	if (GetAsyncKeyState(VK_LEFT) & 0x8000)
	{
		if (standing_block_neighbor.left == BLOCK_TYPE_EMPTY &&
			y != (player->getStandingBlockY() + 0.5f))
		{
			if (y > (player->getStandingBlockY() + 0.5f))
			{
				move_y = -(speed * delta_time);
				/// y가 중앙값보다 크고, 둘 사이 거리가 이동량보다 작을 경우 딱 중앙에 도달할 정도만 이동. abs는 cmath의 절댓값 함수
				if (std::abs(y - (player->getStandingBlockY() + 0.5f)) < (speed * delta_time))
				{
					move_y = - std::abs(y - (player->getStandingBlockY() + 0.5f));
				}
			}
			else if (y < (player->getStandingBlockY() + 0.5f))
			{
				move_y = (speed * delta_time);
				if (std::abs(y - (player->getStandingBlockY() + 0.5f)) < (speed * delta_time))
				{
					move_y = std::abs(y - (player->getStandingBlockY() + 0.5f));
				}
			}
		}
		else
		{
			move_x = -(speed * delta_time);
		}
		
	} // LEFT
	else if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
	{
		if (standing_block_neighbor.right == BLOCK_TYPE_EMPTY &&
			y != (player->getStandingBlockY() + 0.5f))
		{
			if (y > (player->getStandingBlockY() + 0.5f))
			{
				move_y = -(speed * delta_time);
				/// y가 중앙값보다 크고, 둘 사이 거리가 이동량보다 작을 경우 딱 중앙에 도달할 정도만 이동. abs는 cmath의 절댓값 함수
				if (std::abs(y - (player->getStandingBlockY() + 0.5f)) < (speed * delta_time))
				{
					move_y = - std::abs(y - (player->getStandingBlockY() + 0.5f));
				}
			}
			else if (y < (player->getStandingBlockY() + 0.5f))
			{
				move_y = (speed * delta_time);
				/// y가 중앙값보다 작고, 둘 사이 거리가 이동량보다 작을 경우 딱 중앙에 도달할 정도만 이동. abs는 cmath의 절댓값 함수
				if (std::abs(y - (player->getStandingBlockY() + 0.5f)) < (speed * delta_time))
				{
					move_y = std::abs(y - (player->getStandingBlockY() + 0.5f));
				}
			}
		}
		else
		{
			move_x = (speed * delta_time);
		}
	} // RIGHT
	else if (GetAsyncKeyState(VK_UP) & 0x8000)
	{
		///윗쪽이 비어 있으며, 블럭 중앙에 있지 않을 경우
		if (standing_block_neighbor.up == BLOCK_TYPE_EMPTY &&
			x != (player->getStandingBlockX() + 0.5f))
		{
			/// 블럭 중앙에 빙해 큰지, 작은지에 따라 다르게 동작
			if (x > (player->getStandingBlockX() + 0.5f))
			{
				move_x = -(speed * delta_time);
				/// x가 중앙값보다 크고, 둘 사이 거리가 이동량보다 작을 경우 딱 중앙에 도달할 정도만 이동. abs는 cmath의 절댓값 함수
				if (std::abs(x - (player->getStandingBlockX() + 0.5f)) < (speed * delta_time))
				{
					move_x = - std::abs(x - (player->getStandingBlockX() + 0.5f));
				}
			}
			else if (x < (player->getStandingBlockX() + 0.5f))
			{
				move_x = (speed * delta_time);
				/// x가 중앙값보다 작고, 둘 사이 거리가 이동량보다 작을 경우 딱 중앙에 도달할 정도만 이동. abs는 cmath의 절댓값 함수
				if (std::abs(x - (player->getStandingBlockX() + 0.5f)) < (speed * delta_time))
				{
					move_x = std::abs(x - (player->getStandingBlockX() + 0.5f));
				}
			}	
		}
		else
		{
			/// 블럭 중앙에 있어서 이 방향으로 움직일 수 있을 경우
			move_y = -(speed * delta_time);
		}
	} // UP
	else if (GetAsyncKeyState(VK_DOWN) & 0x8000)
	{
		if (standing_block_neighbor.down == BLOCK_TYPE_EMPTY &&
			x != (player->getStandingBlockX() + 0.5f))
		{
			if (x > (player->getStandingBlockX() + 0.5f))
			{
				move_x = -(speed * delta_time);
				/// x가 중앙값보다 크고, 둘 사이 거리가 이동량보다 작을 경우 딱 중앙에 도달할 정도만 이동. abs는 cmath의 절댓값 함수
				if (std::abs(x - (player->getStandingBlockX() + 0.5f)) < (speed * delta_time))
				{
					move_x = - std::abs(x - (player->getStandingBlockX() + 0.5f));
				}
			}
			else if (x < (player->getStandingBlockX() + 0.5f))
			{
				move_x = (speed * delta_time);
				/// x가 중앙값보다 작고, 둘 사이 거리가 이동량보다 작을 경우 딱 중앙에 도달할 정도만 이동. abs는 cmath의 절댓값 함수
				if (std::abs(x - (player->getStandingBlockX() + 0.5f)) < (speed * delta_time))
				{
					move_x = std::abs(x - (player->getStandingBlockX() + 0.5f));
				}
			}
		}
		else
		{
			move_y = (speed * delta_time);
		}
	} // DOWN

	/// 움직일 수 있을 경우에만 실제로 움직임을 적용
	if (canMovePlayer(move_x, move_y) == 1)
	{
		player->setLogicalPositionX(x + move_x);
		player->setLogicalPositionY(y + move_y);
	}

	/*
	if (player->getLogicalPositionX() > player->getStandingBlockX() + 0.5f)
	{
		/// 플레이어가 블럭 오른쪽으로 기울어져 있을 때, 블록 오른쪽이 벽인지 검사
		int right_type = standing_block_neighbor.right;
		if (right_type != BLOCK_TYPE_EMPTY)
		{
			/// 벽일 경우 더 나아가지 못하므로 중앙값으로 변경
			player->setLogicalPositionX(player->getStandingBlockX() + 0.5f);
		}
	}
	else if (player->getLogicalPositionX() < player->getStandingBlockX() + 0.5f)
	{
		/// 플레이어가 블럭 왼쪽으로 기울어져 있을 때, 블록 왼쪽이 벽인지 검사
		int left_type = standing_block_neighbor.left;
		if (left_type != BLOCK_TYPE_EMPTY)
		{
			/// 벽일 경우 더 나아가지 못하므로 중앙값으로 변경
			player->setLogicalPositionX(player->getStandingBlockX() + 0.5f);
		}
	}
	else if (player->getLogicalPositionY() > player->getStandingBlockY() + 0.5f)
	{
		/// 플레이어가 블럭 아래쪽으로 기울어져 있을 때, 블록 아래쪽이 벽인지 검사
		int down_type = standing_block_neighbor.down;
		if (down_type != BLOCK_TYPE_EMPTY)
		{
			/// 벽일 경우 더 나아가지 못하므로 중앙값으로 변경
			player->setLogicalPositionY(player->getStandingBlockY() + 0.5f);
		}
	}
	else if (player->getLogicalPositionY() < player->getStandingBlockY() + 0.5f)
	{
		/// 플레이어가 블럭 위쪽으로 기울어져 있을 때, 블록 위쪽이 벽인지 검사
		int up_type = standing_block_neighbor.up;
		if (up_type != BLOCK_TYPE_EMPTY)
		{
			/// 벽일 경우 더 나아가지 못하므로 중앙값으로 변경
			player->setLogicalPositionY(player->getStandingBlockY() + 0.5f);
		}
	}
	*/
}


void GameObject::updateData()
{
	player->updateData();
	screen_section = player->getSection();
}