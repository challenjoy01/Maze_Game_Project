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
	/// 거리 맵 생성
	findDistance();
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
	/*
	//if (map.getRoadCount() != MAZE_ROAD_COUNT)
	//{
	//	wchar_t buffer[128]; // 문자열을 담을 버퍼

	//	wsprintf(buffer, L"%d %d", MAZE_ROAD_COUNT, map.getRoadCount());
	//	MessageBox(NULL, buffer, L"", MB_OK);
	//}
	*/

	/// 플레이어를 생성 및 배치
	temp_index = findEmptyBlock();
	player = new Player(maze_road[temp_index].x, maze_road[temp_index].y);
	/// 부모 포인터 배열에 업캐스팅해서 저장
	dynamic_object.push_back(player);

	/// 화면 구역을 플레이어 구역으로 지정
	screen_section = player->getSection();

	/// 방문 구역 벡터를 구역 수에 맞춰서 생성
	for (int count = 0; count < (MAZE_SIZE / VISIBLE_BLOCK_COLS) * (MAZE_SIZE / VISIBLE_BLOCK_ROWS); count++)
	{
		visited_section.push_back(0);
	}

	/// 현재 구역을 방문했다고 표시
	visited_section[screen_section] = 1;

	/// 적 객체 생성
	for (int enemy_id = 100; enemy_id < 100 + enemy_count; enemy_id++)
	{
		temp_index = findEmptyBlock();
		dynamic_object.push_back(new Enemy(maze_road[temp_index].x, maze_road[temp_index].y, enemy_id));
	}

	/// 아이템 객체 생성
	for (int item_id = 200; item_id < 200 + item_count; item_id++)
	{
		int item_type = 1;
		while (true)
		{
			item_type = (rand() % 6) + 1;
			/// 제외해야 할 아이템 타입이면 아이템 타입 다시 뽑기
			if (item_type != 0 &&
				item_type != 4)
			{
				/// 제외할 타입 아니면 그대로 사용
				break;
			}
		}
		
		temp_index = findEmptyBlock();
		static_object.push_back(new GameItem(maze_road[temp_index].x, maze_road[temp_index].y, item_id, item_type));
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
	float x = player->getLogicalPositionX(); ///< 이동 전 위치 x
	float y = player->getLogicalPositionY(); ///< 이동 전 위치 y
	float speed = player->getSpeed();
	NeighborBlockType standing_block_neighbor = maze_block[player->getStandingBlockX() * MAZE_SIZE + player->getStandingBlockY()].getNeighborType();

	float move_x = 0; /// 움직일 x좌표값
	float move_y = 0; /// 움직일 y좌표값

	/// 플레이어 움직임 처리. else if로 중복 입력 방지
	/// 뚫려 있는 방향인데 현재 위치가 블럭의 중앙이 아닐 경우에는 블럭 중앙으로 이동
	if (GetAsyncKeyState(VK_LEFT) & 0x8000)
	{
		/// 보고 있는 방향 갱신
		player->setLookingDirection(LEFT);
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
		/// 보고 있는 방향 갱신
		player->setLookingDirection(RIGHT);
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
		/// 보고 있는 방향 갱신
		player->setLookingDirection(UP);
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
		/// 보고 있는 방향 갱신
		player->setLookingDirection(DOWN);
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
	/// 플레이어 데이터 업데이트
	player->updateData();

	/// 적 객체 데이터 업데이트
	for (int index = 1; index < dynamic_object.size(); index++)
	{
		/// 죽은 객체면 다음 객체로 넘어가기
		if (dynamic_object[index]->getIsAlive() == 0)
		{
			continue;
		}
		static_cast<Enemy*>(dynamic_object[index])->updateData();
	}

	/// 화면 구역을 플레이어의 구역으로 업데이트
	screen_section = player->getSection();

	/// 방문한 section을 방문했다고 표시
	visited_section[screen_section] = 1;
}


void GameObject::moveEnemy(float delta_time)
{
	/// 플레이어의 움직임이 끝났고, GameObject updateData가 실행되지 않은 상황을 가정한 조건문입니다.
	/// 정확히는 플레이어는 움직였지만 player의 standing_block는 갱신되지 않은 상태입니다.
	/// standing_block에 변화가 생겼을 경우 true
	if (player->getStandingBlockX() != (int)player->getLogicalPositionX() ||
		player->getStandingBlockY() != (int)player->getLogicalPositionY())
	{
		/// 거리 맵 재구성
		findDistance();
	}

	/// 적 객체 순회
	for (int index = 1; index < dynamic_object.size(); index++)
	{
		/// 죽은 객체일 경우
		if (dynamic_object[index]->getIsAlive() == 0)
		{
			/// 다음 객체로 넘어가기
			continue;
		}

		/// 뒤로 가기 모드인 경우
		if (static_cast<Enemy*>(dynamic_object[index])->move_back_count > 0)
		{
			moveEnemyBackward(delta_time, index);
			static_cast<Enemy*>(dynamic_object[index])->move_back_count -= 1;
			continue;
		}
		/// 플레이어가 움직인 후, 플레이어가 움직인 위치를 목표로 움직입니다.

		/// 적이 현재 서 있는 블록 저장
		POINT enemy_standing;
		enemy_standing.x = (int)dynamic_object[index]->getLogicalPositionX();
		enemy_standing.y = (int)dynamic_object[index]->getLogicalPositionY();
		
		/// 움직일 방향
		int move_direction = CENTER;

		/// 플레이어와의 거리
		int standing_distance_count = distance_map[enemy_standing.x][enemy_standing.y].distance;

		/// 적이 서 있는 블록에서 어느 쪽으로 치우쳐져 있는지 판단
		float diff_x = dynamic_object[index]->getLogicalPositionX() - (enemy_standing.x + 0.5f);
		float diff_y = dynamic_object[index]->getLogicalPositionY() - (enemy_standing.y + 0.5f);
		int direction_by_center = CENTER;
		if (diff_x > 0)
		{
			direction_by_center = RIGHT;
		}
		else if (diff_x < 0)
		{
			direction_by_center = LEFT;
		}

		if (diff_y > 0)
		{
			direction_by_center = DOWN;
		}
		else if (diff_y < 0)
		{
			direction_by_center = UP;
		}
		

		/// 정확히 중앙에 있을 때
		if (direction_by_center == CENTER)
		{
			/// 각 방향을 순회하며 플레이어와 가까운 방향을 탐색
			for (int direction = 0; direction < 4; direction++)
			{
				/// 지금 기준 direction 방향의 좌표 가져오기
				POINT direction_point = Direction::getPointByDirection(enemy_standing, direction);

				/// 가져온 좌표 방향이 더 가깝고, 비어 있는 길이 맞을 경우
				if (standing_distance_count > distance_map[direction_point.x][direction_point.y].distance &&
					distance_map[direction_point.x][direction_point.y].distance >= 0)
				{
					move_direction = direction;
					break;
				} // if
			}
		} // if
		else
		{
			/// 블럭이 중앙이 아니라 치우쳐진 상태일 때

			/// 치우쳐진 방향의 블럭 좌표 가져오기
			POINT direction_point = Direction::getPointByDirection(enemy_standing, direction_by_center);

			/// 만약 적이 다음 블럭으로 향하는 중이였다면(치우쳐진 방향 그대로 가면 되는 상황일 때)
			if (standing_distance_count > distance_map[direction_point.x][direction_point.y].distance &&
				distance_map[direction_point.x][direction_point.y].distance >= 0)
			{
				move_direction = direction_by_center;
			} // if
			else
			{
				/// 일단 중앙을 거쳐 가야 하는 상황일 때
				move_direction = CENTER;
			}
		} // else
		


		/// 실제 움직이는 부분
		/// 현재 좌표
		float current_logical_x = dynamic_object[index]->getLogicalPositionX();
		float current_logical_y = dynamic_object[index]->getLogicalPositionY();

		/// 움직인 뒤의 좌표
		float next_logical_x = current_logical_x;
		float next_logical_y = current_logical_y;

		/// 움직일 길이
		float move_length = dynamic_object[index]->getSpeed() * delta_time;
		
		/// 움직여야 할 방향에 따라 다르게 움직임
		switch (move_direction)
		{
			case CENTER:
			{
				/// 움직일 거리보다 중앙까지의 거리가 가깝고, 중앙까지의 거리가 0이 아닐 때
				if (std::abs(diff_x) < move_length && diff_x != 0)
				{
					/// 중앙보다 오른쪽일 경우
					if (diff_x > 0)
					{
						next_logical_x = current_logical_x - std::abs(diff_x);
					}
					/// 중앙보다 왼쪽일 경우
					else if (diff_x < 0)
					{
						next_logical_x = current_logical_x + std::abs(diff_x);
					}
				}
				else if (std::abs(diff_y) < move_length && diff_y != 0)
				{
					/// 중앙보다 아래쪽일 경우
					if (diff_y > 0)
					{
						next_logical_y = current_logical_y - std::abs(diff_y);
					}
					/// 중앙보다 위쪽일 경우
					else if (diff_y < 0)
					{
						next_logical_y = current_logical_y + std::abs(diff_y);
					}
				}
				else
				{
					/// 움직일 거리보다 중앙까지의 거리가 가깝지 않을 경우 중앙으로 move_length 만큼 움직이기
					if (diff_x > 0)
					{
						next_logical_x = current_logical_x - move_length;
					}
					else if(diff_x < 0)
					{
						next_logical_x = current_logical_x + move_length;
					}

					if (diff_y > 0)
					{
						next_logical_y = current_logical_y - move_length;
					}
					else if (diff_y < 0)
					{
						next_logical_y = current_logical_y + move_length;
					}
				}
			}
			break;
			case UP:
			{
				next_logical_y = current_logical_y - move_length;
			}
			break;
			case RIGHT:
			{
				next_logical_x = current_logical_x + move_length;
			}
			break;
			case DOWN:
			{
				next_logical_y = current_logical_y + move_length;
			}
			break;
			case LEFT:
			{
				next_logical_x = current_logical_x - move_length;
			}
			break;
		}// switch
		
		/// 적 객체끼리 충돌이 있는지 검사
		Gdiplus::RectF enemy_rectF = { next_logical_x - 0.5f, next_logical_y - 0.5f, 1, 1 }; ///< 현재 객체의 이동 완료 후 예상 RectF
		bool is_touched = false;
		int touched_index = 0; /// 접촉 발생한 객체 인덱스
		for (int touch_check_index = 1; touch_check_index < dynamic_object.size(); touch_check_index++)
		{
			if (index == touch_check_index || dynamic_object[touch_check_index]->getIsAlive() == 0)
			{
				continue;
			}
			float check_enemy_logical_x = dynamic_object[touch_check_index]->getLogicalPositionX();
			float check_enemy_logical_y = dynamic_object[touch_check_index]->getLogicalPositionY();

			Gdiplus::RectF check_enemy_rectF = { check_enemy_logical_x - 0.5f, check_enemy_logical_y - 0.5f, 1, 1 };
			/// 충돌 있으면
			if (enemy_rectF.IntersectsWith(check_enemy_rectF))
			{
				touched_index = touch_check_index;
				is_touched = true;
			}
		}

		if (is_touched == false)
		{
			/// 바뀐 좌표 적용
			dynamic_object[index]->setLogicalPositionX(next_logical_x);
			dynamic_object[index]->setLogicalPositionY(next_logical_y);
		}
		else
		{
			/// 겹쳤을 때
			POINT index_enemy_point;
			index_enemy_point.x = dynamic_object[index]->getStandingBlockX();
			index_enemy_point.y = dynamic_object[index]->getStandingBlockY();
			POINT touched_index_enemy_point;
			touched_index_enemy_point.x = dynamic_object[touched_index]->getStandingBlockX();
			touched_index_enemy_point.y = dynamic_object[touched_index]->getStandingBlockY();
			/// index의 거리가 더 멀때
			if (distance_map[index_enemy_point.x][index_enemy_point.y].distance > distance_map[touched_index_enemy_point.x][touched_index_enemy_point.y].distance)
			{
				if (static_cast<Enemy*>(dynamic_object[index])->move_back_count == 0)
				{
					static_cast<Enemy*>(dynamic_object[index])->move_back_count = 60;
					moveEnemyBackward(delta_time, index);
					static_cast<Enemy*>(dynamic_object[index])->move_back_count -= 1;
				}
			}
			else
			{
				if (static_cast<Enemy*>(dynamic_object[touched_index])->move_back_count == 0)
				{
					/// 충돌했는데 저쪽이 더 멀면 쟤가 멀어집니다.
					static_cast<Enemy*>(dynamic_object[touched_index])->move_back_count = 60;
					moveEnemyBackward(delta_time, touched_index);
					static_cast<Enemy*>(dynamic_object[touched_index])->move_back_count -= 1;

					/// 내꺼엔 바뀐 좌표 적용
					dynamic_object[index]->setLogicalPositionX(next_logical_x);
					dynamic_object[index]->setLogicalPositionY(next_logical_y);
				}
			}
		}// else
	}// for
}// moveEnemy


void GameObject::moveEnemyBackward(float delta_time, int index)
{
	/// 플레이어의 움직임이 끝났고, GameObject updateData가 실행되지 않은 상황을 가정한 조건문입니다.
	/// 정확히는 플레이어는 움직였지만 player의 standing_block는 갱신되지 않은 상태입니다.
	/// standing_block에 변화가 생겼을 경우 true
	if (player->getStandingBlockX() != (int)player->getLogicalPositionX() ||
		player->getStandingBlockY() != (int)player->getLogicalPositionY())
	{
		/// 거리 맵 재구성
		findDistance();
	}

	/// 죽은 객체일 경우
	if (dynamic_object[index]->getIsAlive() == 0)
	{
		/// 다음 객체로 넘어가기
		return;
	}
	/// 플레이어가 움직인 후, 플레이어가 움직인 위치의 반대를 목표로 움직입니다.

	/// 적이 현재 서 있는 블록 저장
	POINT enemy_standing;
	enemy_standing.x = (int)dynamic_object[index]->getLogicalPositionX();
	enemy_standing.y = (int)dynamic_object[index]->getLogicalPositionY();

	/// 움직일 방향
	int move_direction = CENTER;

	/// 플레이어와의 거리
	int standing_distance_count = distance_map[enemy_standing.x][enemy_standing.y].distance;

	/// 적이 서 있는 블록에서 어느 쪽으로 치우쳐져 있는지 판단
	float diff_x = dynamic_object[index]->getLogicalPositionX() - (enemy_standing.x + 0.5f);
	float diff_y = dynamic_object[index]->getLogicalPositionY() - (enemy_standing.y + 0.5f);
	int direction_by_center = CENTER;
	if (diff_x > 0)
	{
		direction_by_center = RIGHT;
	}
	else if (diff_x < 0)
	{
		direction_by_center = LEFT;
	}

	if (diff_y > 0)
	{
		direction_by_center = DOWN;
	}
	else if (diff_y < 0)
	{
		direction_by_center = UP;
	}


	/// 정확히 중앙에 있을 때
	if (direction_by_center == CENTER)
	{
		/// 각 방향을 순회하며 플레이어와 가까운 방향을 탐색
		for (int direction = 0; direction < 4; direction++)
		{
			/// 지금 기준 direction 방향의 좌표 가져오기
			POINT direction_point = Direction::getPointByDirection(enemy_standing, direction);

			/// 가져온 좌표 방향이 더 가깝고, 비어 있는 길이 맞을 경우
			if (standing_distance_count < distance_map[direction_point.x][direction_point.y].distance &&
				distance_map[direction_point.x][direction_point.y].distance >= 0)
			{
				move_direction = direction;
				break;
			} // if
		}
	} // if
	else
	{
		/// 블럭이 중앙이 아니라 치우쳐진 상태일 때

		/// 치우쳐진 방향의 블럭 좌표 가져오기
		POINT direction_point = Direction::getPointByDirection(enemy_standing, direction_by_center);

		/// 만약 적이 다음 블럭으로 향하는 중이였다면(치우쳐진 방향 그대로 가면 되는 상황일 때)
		if (standing_distance_count < distance_map[direction_point.x][direction_point.y].distance &&
			distance_map[direction_point.x][direction_point.y].distance >= 0)
		{
			move_direction = direction_by_center;
		} // if
		else
		{
			/// 일단 중앙을 거쳐 가야 하는 상황일 때
			move_direction = CENTER;
		}
	} // else

	/// 실제 움직이는 부분
	/// 현재 좌표
	float current_logical_x = dynamic_object[index]->getLogicalPositionX();
	float current_logical_y = dynamic_object[index]->getLogicalPositionY();

	/// 움직일 길이
	float move_length = dynamic_object[index]->getSpeed() * delta_time;

	/// 움직여야 할 방향에 따라 다르게 움직임
	switch (move_direction)
	{
	case CENTER:
	{
		/// 움직일 거리보다 중앙까지의 거리가 가깝고, 중앙까지의 거리가 0이 아닐 때
		if (std::abs(diff_x) < move_length && diff_x != 0)
		{
			/// 중앙보다 오른쪽일 경우
			if (diff_x > 0)
			{
				dynamic_object[index]->setLogicalPositionX(current_logical_x - std::abs(diff_x));
			}
			/// 중앙보다 왼쪽일 경우
			else if (diff_x < 0)
			{
				dynamic_object[index]->setLogicalPositionX(current_logical_x + std::abs(diff_x));
			}
		}
		else if (std::abs(diff_y) < move_length && diff_y != 0)
		{
			/// 중앙보다 아래쪽일 경우
			if (diff_y > 0)
			{
				dynamic_object[index]->setLogicalPositionY(current_logical_y - std::abs(diff_y));
			}
			/// 중앙보다 위쪽일 경우
			else if (diff_y < 0)
			{
				dynamic_object[index]->setLogicalPositionY(current_logical_y + std::abs(diff_y));
			}
		}
		else
		{
			/// 움직일 거리보다 중앙까지의 거리가 가깝지 않을 경우 중앙으로 move_length 만큼 움직이기
			if (diff_x > 0)
			{
				dynamic_object[index]->setLogicalPositionX(current_logical_x - move_length);
			}
			else if (diff_x < 0)
			{
				dynamic_object[index]->setLogicalPositionX(current_logical_x + move_length);
			}

			if (diff_y > 0)
			{
				dynamic_object[index]->setLogicalPositionY(current_logical_y - move_length);
			}
			else if (diff_y < 0)
			{
				dynamic_object[index]->setLogicalPositionY(current_logical_y + move_length);
			}
		}
	}
	break;
	case UP:
	{
		dynamic_object[index]->setLogicalPositionY(current_logical_y - move_length);
	}
	break;
	case RIGHT:
	{
		dynamic_object[index]->setLogicalPositionX(current_logical_x + move_length);
	}
	break;
	case DOWN:
	{
		dynamic_object[index]->setLogicalPositionY(current_logical_y + move_length);
	}
	break;
	case LEFT:
	{
		dynamic_object[index]->setLogicalPositionX(current_logical_x - move_length);
	}
	break;
	}

}

void GameObject::findDistance()
{
	/// 너비 우선 탐색 알고리즘을 이용해 거리 지도 만들기
	/// 알고리즘은 생각해 낸 것이 아니라 찾은 것이고, 코드는 직접 짠 코드
	
	/// 거리 나타낸 맵을 초기화
	for (int x = 0; x < MAZE_SIZE; x++)
	{
		for (int y = 0; y < MAZE_SIZE; y++)
		{
			distance_map[x][y].x = x;
			distance_map[x][y].y = y;
			distance_map[x][y].distance = -1;
		}
	}

	/// 현재 위치 저장(시점 상관없이 정확히 계산하기 위해서 getStandingBlock 대신 (int)getLogicalPositionY() 이용)
	int player_standing_x = (int)player->getLogicalPositionX();
	int player_standing_y = (int)player->getLogicalPositionY();

	/// 현재 위치의 거리를 0으로 설정
	distance_map[player_standing_x][player_standing_y].distance = 0;
	std::queue<POINT> set_distance_queue;
	set_distance_queue.push({ player_standing_x, player_standing_y });

	while (set_distance_queue.size() > 0)
	{
		/// 새 칸 꺼내기
		POINT point = set_distance_queue.front();
		set_distance_queue.pop();

		/// 새 칸이 플레이어와 얼마만큼의 거리를 가지는지를 꺼내오기 
		int distance_count = distance_map[point.x][point.y].distance;

		/// 새 칸의 이웃 상태 가져오기
		NeighborBlockType point_neighbor = maze_block[point.x * MAZE_SIZE + point.y].getNeighborType();

		/// 주변 빈 칸에 거리를 기록하고 큐에 넣기
		if (point_neighbor.up == BLOCK_TYPE_EMPTY)
		{
			if (distance_map[point.x][point.y - 1].distance == -1)
			{
				/// 거리 기록 후 큐에 넣기
				distance_map[point.x][point.y - 1].distance = distance_count + 1;
				set_distance_queue.push({ point.x, point.y - 1 });
			}
		}
		if (point_neighbor.right == BLOCK_TYPE_EMPTY)
		{
			if (distance_map[point.x + 1][point.y].distance == -1)
			{
				/// 거리 기록 후 큐에 넣기
				distance_map[point.x + 1][point.y].distance = distance_count + 1;
				set_distance_queue.push({ point.x + 1, point.y });
			}
		}
		if (point_neighbor.down == BLOCK_TYPE_EMPTY)
		{
			if (distance_map[point.x][point.y + 1].distance == -1)
			{
				/// 거리 기록 후 큐에 넣기
				distance_map[point.x][point.y + 1].distance = distance_count + 1;
				set_distance_queue.push({ point.x, point.y + 1 });
			}
		}
		if (point_neighbor.left == BLOCK_TYPE_EMPTY)
		{
			if (distance_map[point.x - 1][point.y].distance == -1)
			{
				/// 거리 기록 후 큐에 넣기
				distance_map[point.x - 1][point.y].distance = distance_count + 1;
				set_distance_queue.push({ point.x - 1, point.y });
			}
		}
	}// while
} // findDistance()


void GameObject::touchEvent()
{
	int player_standing_x = (int)dynamic_object[0]->getLogicalPositionX();
	int player_standing_y = (int)dynamic_object[0]->getLogicalPositionY();

	/// 플레이어와 아이템이 접촉했는지 검사
	/// 아이템 객체 순회
	for (int index = 0; index < static_object.size(); index++)
	{
		int item_standing_x = static_object[index]->getStandingBlockX();
		int item_standing_y = static_object[index]->getStandingBlockY();

		//아이템 객체가 플레이어 주변에 있을 때
		if ((item_standing_x >= player_standing_x - 1 &&
			item_standing_x <= player_standing_x + 1) &&
			(item_standing_y >= player_standing_y - 1 &&
				item_standing_y <= player_standing_y + 1))
		{
			/// x, y 거리(제곱할 용도여서 음수던 양수던 상관없음)
			float distance_x = player->getLogicalPositionX() - (item_standing_x + 0.5f);
			float distance_y = player->getLogicalPositionY() - (item_standing_y + 0.5f);

			/// 플레이어와 아이템 사이 거리의 제곱 
			float distance_square = 0;
			distance_square = distance_x * distance_x + distance_y * distance_y;
			/// 겹쳤는지 검사(제곱한 길이끼리 비교)
			if (distance_square < (1 * 1))
			{
				/// 거리 제곱한 길이가 반지름 * 2의 제곱보다 작을 때 접촉했다고 판정
				/// 접촉했다면
				playerTouchItem(index);
			}
		}
	}


	/// 플레이어와 적이 접촉했는지 검사
	/// 적 객체 순회
	for (int index = 1; index < dynamic_object.size(); index++)
	{
		/// 죽은 객체일 경우 다음 객체로 넘어가기
		if (dynamic_object[index]->getIsAlive() == 0)
		{
			continue;
		}
		int enemy_standing_x = (int)dynamic_object[index]->getLogicalPositionX();
		int enemy_standing_y = (int)dynamic_object[index]->getLogicalPositionY();

		///적 객체가 플레이어 주변에 있을 때
		if ((enemy_standing_x >= player_standing_x - 1 &&
			enemy_standing_x <= player_standing_x + 1) &&
			(enemy_standing_y >= player_standing_y - 1 &&
			enemy_standing_y <= player_standing_y + 1))
		{
			/// x, y 거리(제곱할 용도여서 음수던 양수던 상관없음)
			float distance_x = player->getLogicalPositionX() - dynamic_object[index]->getLogicalPositionX();
			float distance_y = player->getLogicalPositionY() - dynamic_object[index]->getLogicalPositionY();

			/// 플레이어와 적 사이 거리의 제곱 
			float distance_square = 0;
			distance_square = distance_x * distance_x + distance_y * distance_y;
			/// 겹쳤는지 검사(제곱한 길이끼리 비교)
			if (distance_square < (1 * 1))
			{
				/// 거리 제곱한 길이가 반지름 * 2의 제곱보다 작을 때 접촉했다고 판정
				/// 접촉했다면
				playerTouchEnemy(index);
			}
		}
	}
}

void GameObject::playerTouchItem(int index)
{
	/// 아이템 종류에 따라 다른 동작
	GameItem* item_pointer = static_cast<GameItem*>(static_object[index]);
	int item_type = item_pointer->getItemType();

	switch (item_type)
	{
		case ITEM_TYPE_ATTACK:
		{
			player->setAttack(player->getAttack() + 10);
		}
		break;
		case ITEM_TYPE_HP:
		{
			player->setHp(player->getHp() + 20);
		}
		break;
		case ITEM_TYPE_SPEED:
		{
			player->setSpeed(player->getSpeed() + 0.1);
		}
		break;
		case ITEM_TYPE_LIFE:
		{
			// 목숨 추가 기능 넣을 생각이면 사용
		}
		break;
		case ITEM_TYPE_SKILL_BREAK_BLOCK:
		{
			player->setSkillCountBreakBlock(player->getSkillCountBreakBlock() + 1);
		}
		break;
		case ITEM_TYPE_SKILL_RANDOM_TELEPORT:
		{
			player->setSkillCountRandomTeleport(player->getSkillCountRandomTeleport() + 1);
		}
		break;
		default:
			break;
	}// switch


	/// 아이템의 위치를 이동

	/// 이동할 위치
	POINT new_position;

	/// 이동할 위치가 플레이어로부터 최소 얼마나 떨어져야 하는지
	int distance_min_to_player = 5;

	/// 이동할 위치 뽑기
	while (true)
	{
		new_position = getRandomTeleportPoint();
		/// 이 위치의 플레이어부터의 거리 검사(-1이 자동으로 걸러지므로 벽으로 이동되는 것이 자동으로 걸러짐)
		if (distance_map[new_position.x][new_position.y].distance < 7)
		{
			/// 다시 뽑기
			continue;
		}

		/// 여기까지 오면 문제 없음
		break;
	}
	/// 위치 이동
	static_object[index]->setStandingBlockX(new_position.x);
	static_object[index]->setStandingBlockY(new_position.y);
	static_object[index]->setLogicalPositionX(new_position.x + 0.5f);
	static_object[index]->setLogicalPositionY(new_position.y + 0.5f);
	static_object[index]->setSection();

	/// 아이템 종류 랜덤으로 변경
	int new_item_type = 1;
	while (true)
	{
		new_item_type = (rand() % 6) + 1;
		/// 제외해야 할 아이템 타입이면 아이템 타입 다시 뽑기
		if (new_item_type != 0 &&
			new_item_type != 4)
		{
			/// 제외할 타입 아니면 그대로 사용
			break;
		}
	}

	item_pointer->setItemType(new_item_type);
}

void GameObject::playerTouchEnemy(int index)
{
	/// 플레이어와 적이 접촉했을 경우
	/// 서로에게 피해를 주고받기
	player->setHp(player->getHp() - dynamic_object[index]->getAttack());
	dynamic_object[index]->setHp(dynamic_object[index]->getHp() - player->getAttack());

	/// 적의 위치를 이동

	/// 이동할 위치
	POINT new_position;

	/// 이동할 위치가 플레이어로부터 최소 얼마나 떨어져야 하는지
	int distance_min_to_player = 7;

	/// 이동할 위치 뽑기
	while (true)
	{
		new_position = getRandomTeleportPoint();
		/// 이 위치의 플레이어부터의 거리 검사(-1이 자동으로 걸러지므로 벽으로 이동되는 것이 자동으로 걸러짐)
		if (distance_map[new_position.x][new_position.y].distance < 7)
		{
			/// 다시 뽑기
			continue;
		}

		/// 여기까지 오면 문제 없음
		break;
	}

	/// 위치 이동
	dynamic_object[index]->setLogicalPositionX(new_position.x + 0.5f);
	dynamic_object[index]->setLogicalPositionY(new_position.y + 0.5f);
}

POINT GameObject::getRandomTeleportPoint()
{
	POINT new_position;
	/// 범위는 1에서 28로 제한

	while (true)
	{
		new_position.x = rand() % 27 + 1;
		new_position.y = rand() % 27 + 1;

		/// 플레이어로부터 2칸 이상의 위치만 텔레포트 가능(-1이 자동으로 걸러지므로 벽으로 이동되는 것이 자동으로 걸러짐)
		if (distance_map[new_position.x][new_position.y].distance <= 1)
		{
			/// 다시 뽑기
			continue;
		}

		/// 겹침이 있는지
		int standing_same = false;

		/// 아이템과 겹치는 위치가 아닌지 검사
		for (int index = 0; index < static_object.size(); index++)
		{
			// 좌표가 겹칠 경우
			if (static_object[index]->getStandingBlockX() == new_position.x &&
				static_object[index]->getStandingBlockY() == new_position.y)
			{
				standing_same = true;
			}
		}
		
		if (standing_same == true)
		{
			continue;
		}

		/// 적과 겹치는 위치가 아닌지 검사
		for (int index = 1; index < dynamic_object.size(); index++)
		{
			// 적 주변 좌표일 경우
			if ((dynamic_object[index]->getStandingBlockX() -1 <= new_position.x &&
				dynamic_object[index]->getStandingBlockX() + 1 >= new_position.x) &&
				(dynamic_object[index]->getStandingBlockY() - 1 <= new_position.y &&
				dynamic_object[index]->getStandingBlockY() + 1 >= new_position.y))
			{
				standing_same = true;
			}
		}

		if (standing_same == true)
		{
			continue;
		}

		/// 여기까지 도달하면 문제 없는 좌표임
		break;
	}// while

	return new_position;
} //getRandomTeleportIndex

void GameObject::playerRandomTeleport()
{
	int skill_count = player->getSkillCountRandomTeleport();
	/// 순간이동 횟수가 남아 있을 경우
	if (skill_count > 0)
	{
		/// 순간이동할 좌표 탐색
		POINT teleport_point = getRandomTeleportPoint();

		/// 순간이동
		player->setLogicalPositionX(teleport_point.x + 0.5f);
		player->setLogicalPositionY(teleport_point.y + 0.5f);

		/// 플레이어 데이터 업데이트
		player->updateData();

		/// 화면 구역을 플레이어의 구역으로 업데이트
		screen_section = player->getSection();

		/// 방문한 section을 방문했다고 표시
		visited_section[screen_section] = 1;

		/// 순간이동 횟수 1회 차감
		player->setSkillCountRandomTeleport(skill_count - 1);

		/// 순간이동 후 플레이어부터의 거리 맵 다시 그리기
		findDistance();
	}
}


void GameObject::switchBreakBlockMode()
{
	/// 1과 xor 비트 연산( 1 xor 1이면 0, 0 xor 1이면 1)
	break_block_mode ^= 1;
}

int GameObject::getBreakBlockMode()
{
	return break_block_mode;
}

void GameObject::breakLookingDirectionBlock()
{
	int skill_count = player->getSkillCountBreakBlock();
	/// 스킬 사용 횟수가 남아 있을 경우
	if (skill_count > 0)
	{
		/// 보고 있는 블록 위치 가져오기
		POINT standing_point;
		standing_point.x = player->getStandingBlockX();
		standing_point.y = player->getStandingBlockY();

		POINT looking_block = Direction::getPointByDirection(standing_point, player->getLookingDirection());

		/// 파괴 가능한 벽인지 검사
		if ((looking_block.x > 0 && looking_block.x < MAZE_SIZE - 1) &&
			(looking_block.y > 0 && looking_block.y < MAZE_SIZE - 1))
		{
			/// 빈 칸에 사용했다면 return
			if (maze_block[looking_block.x * MAZE_SIZE + looking_block.y].getBlockType() == BLOCK_TYPE_EMPTY)
			{
				return;
			}

			/// 블럭 파괴
			maze_block[looking_block.x * MAZE_SIZE + looking_block.y].setBlockType(BLOCK_TYPE_EMPTY);
			map.setSurroundingNeighborTypes(looking_block.x, looking_block.y, BLOCK_TYPE_EMPTY);

			/// 블럭 파괴 횟수 1회 차감
			player->setSkillCountBreakBlock(skill_count - 1);

			/// 블럭 파괴 후 플레이어부터의 거리 맵 다시 그리기
			findDistance();
		}
	}// if
}

