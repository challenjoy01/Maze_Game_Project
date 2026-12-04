#include "Map.h"

/**
* @file
* @brief 맵 클래스를 구현한 소스 파일.
* @details 맵 클래스를 구현한 소스 파일.
* @author challenjoy01
*/



Map::Map()
{
	for (int y = 0; y < MAZE_SIZE; y++)
	{
		for (int x = 0; x < MAZE_SIZE; x++)
		{
			maze_block[x][y].setBlock(x, y);
		}
	}
}


void Map::makeMaze()
{
	/// 랜덤 시드 초기화(스코프는 스레드 단위임)
	srand(time(NULL));
	/// 현재 서 있는 위치 변수 초기화
	standing_x = 1;
	standing_y = 1;
	/// 보고 있는 방향 설정
	looking_direction = DOWN;
	/// 첫 시작 위치의 블록 타입을 빈 칸으로 조정
	maze_block[standing_x][standing_y].setBlockType(BLOCK_TYPE_EMPTY);
	setSurroundingNeighborTypes(standing_x, standing_y, BLOCK_TYPE_EMPTY);
	maze_road[0].x = standing_x;
	maze_road[0].y = standing_y;
	maze_road[0].moved_direction = DOWN;
	road_count++;

	/// 탐색
	/// 탐색 완료 후 이동, 관련 처리
	for (int block_index = 1; block_index < empty_block_count; block_index++)
	{
		/// 이동 불가한 위치를 표시하기 위한 변수
		bool movable_front = true;
		bool movable_right = true;
		bool movable_left = true;

		while (true)
		{
			/// 새 칸으로 탐색을 시도한 뒤 결과를 받아서 저장
			int success_result = makeMazeRoad(block_index, movable_front, movable_right, movable_left);

			/// 탐색을 완료한 뒤 이동 불가한 위치가 쌓이지 않도록 초기화
			movable_front = true;
			movable_right = true;
			movable_left = true;

			/// 1일 경우 성공
			if (success_result == 1)
			{
				break;
			}
			else
			{
				/// 더 이상 탐색이 불가능할 경우 미로 생성 종료
				if (success_result == -4)
				{
					return;
				}
				/// 탐색 실패하였을 경우. 현재 위치는 1칸 전으로 후퇴한 상태
				/// 탐색 실패한 위치를 저장
				/// while문을 빠져나가지 않고, 탐색 실패한 위치를 제외하고 다시 탐색
				switch (success_result)
				{
					case 0:
					{
						/// FRONT 방향의 모든 탐색 시도가 실패하였을 경우
						movable_front = false;
						break;
					}
					case -1:
					{
						/// RIGHT 방향의 모든 탐색 시도가 실패하였을 경우
						movable_right = false;
						break;
					}
					case -2:
					{
						/// BACK 방향의 모든 탐색 시도가 실패하였을 경우 - 애초에 BACK 방향으로 안감
						break;
					}
					case -3:
					{
						/// LEFT 방향의 모든 탐색 시도가 실패하였을 경우
						movable_left = false;
						break;
					}
					default:
					{
						break;
					}
				}// switch
			}// else
		}// while
		/// 성공적으로 칸을 추가하였을 때 카운트를 올린다
		road_count++;
	}// for
}

int Map::makeMazeRoad(int road_index, int movable_front, int movable_right, int movable_left)
{
	Block* next_block_pointer = nullptr; ///< 다음 이동할 블럭이 확정되면 주소를 담을 포인터
	int moved_direction = 0; ///< 다음 이동할 방향(바라보는 방향)을 저장할 변수

	/// 특정 방향으로 움직일 수 있는지 기록하는 변수들
	bool can_move_front = movable_front;
	bool can_move_right = movable_right;
	bool can_move_left = movable_left;
	while (true)
	{
		/// 1. 100 미만의 랜덤 값 뽑기
		int direction_rand = rand() % 100;

		/// 2. 정해진 확률에 따라 앞쪽, 오른쪽, 왼쪽으로 이동
		if (direction_rand < next_direction_rate_front)
		{
			if (can_move_front)
			{
				/// 앞으로 이동할 경우
				int next_direction = FRONT; ///< 움직일 방향

				/// 이동할 수 있는지 검사
				if (canMove(next_direction) == 1)
				{
					/// 이동 가능하다면 포인터에 블럭을 담고 break;
					next_block_pointer = getBlockPointerByDirection(standing_x, standing_y, looking_direction, next_direction);
					/// 다음 이동 시 좌, 우로 이동할 확률 증가
					next_direction_rate_front -= DROP_NEXT_DIRECTION_RATE_FRONT;
					/// 전진 확률이 최소값 아래로 떨어질 경우 최솟값으로 복구
					if (next_direction_rate_front < MIN_NEXT_DIRECTION_RATE_FRONT)
					{
						next_direction_rate_front = MIN_NEXT_DIRECTION_RATE_FRONT;
					}
					/// 이동한 실제 방향을 기록
					moved_direction = Direction::getDirectionByLooking(looking_direction, next_direction);
					break; /// 3번으로 이동
				}

				///이동 불가할 경우 이동 불가한 방향이라 표시
				can_move_front = false;
			}			
		}
		else
		{
			/// 좌, 우로 이동할 경우
			if (direction_rand < next_direction_rate_front + (100 - next_direction_rate_front) / 2)
			{
				if (can_move_right)
				{
					/// 우로 이동할 경우
					int next_direction = RIGHT; ///< 움직일 방향

					/// 이동할 수 있는지 검사
					if (canMove(next_direction) == 1)
					{
						/// 이동 가능하다면 포인터에 블럭을 담고 break;
						next_block_pointer = getBlockPointerByDirection(standing_x, standing_y, looking_direction, next_direction);
						/// 다음 이동 시 앞으로 이동할 확률 기본값으로 초기화
						next_direction_rate_front = DEFAULT_NEXT_DIRECTION_RATE_FRONT;
						/// 이동한 실제 방향을 기록
						moved_direction = Direction::getDirectionByLooking(looking_direction, next_direction);
						break; /// 3번으로 이동
					}

					///이동 불가할 경우 이동 불가한 방향이라 표시
					can_move_right = false;
				}
			}
			else
			{
				if (can_move_left)
				{
					/// 좌로 이동할 경우
					int next_direction = LEFT; ///< 움직일 방향

					/// 이동할 수 있는지 검사
					if (canMove(next_direction) == 1)
					{
						/// 이동 가능하다면 포인터에 블럭을 담고 break;
						next_block_pointer = getBlockPointerByDirection(standing_x, standing_y, looking_direction, next_direction);
						/// 다음 이동 시 앞으로 이동할 확률 기본값으로 초기화
						next_direction_rate_front = DEFAULT_NEXT_DIRECTION_RATE_FRONT;
						/// 이동한 실제 방향을 기록
						moved_direction = Direction::getDirectionByLooking(looking_direction, next_direction);
						break; /// 3번으로 이동
					}

					///이동 불가할 경우 이동 불가한 방향이라 표시
					can_move_left = false;
				}
			}// else(좌로 이동)
		}// else(우 또는 좌로 이동)
		
		/// 세 방향 모두 움직일 수 없을 경우
		if (can_move_front == false &&
			can_move_right == false &&
			can_move_left == false)
		{
			/// 탐색 실패한 지점이 시작점일 경우. 즉, 저 이상 미로를 만들 수 없을 경우
			if (standing_maze_road == 0)
			{ 
				return -4;
			}

			/// 현재 칸을 한 칸 전으로 이동
			standing_maze_road--;
			/// 이번 칸이 바로 전 칸(실패해서 되돌아갔다면 되돌아간 칸) 기준 어느 방향인지
			int direction_by_previous_block = Direction::getLookingByDirection(looking_direction, maze_road[standing_maze_road].moved_direction);

			/// 바로 전 칸으로 이동(바로 전 칸으로 돌아가기.)
			standing_x = maze_road[standing_maze_road].x;
			standing_y = maze_road[standing_maze_road].y;
			/// 보고 있는 방향을 바로 전 칸의 방향으로 설정
			looking_direction = maze_road[standing_maze_road].moved_direction;
			return  (0 - direction_by_previous_block); /// 0 == FRONT, -1 == RIGHT, -2 == BACK, -3 == LEFT 
		}

	}// while

	/// 3. 이동 성공 판정이 났을 경우
	
	/// 이동할 칸을 빈 칸으로 설정
	next_block_pointer->setBlockType(BLOCK_TYPE_EMPTY);
	/// 보고 있는 방향을 구조체에 저장
	maze_road[road_index].moved_direction = moved_direction;
	/// 이동한 방향(보고 있는 방향)을 변수에 기록
	looking_direction = moved_direction;
	/// 이동한 칸의 좌표를 기록
	maze_road[road_index].x = next_block_pointer->getStandingBlockX();
	maze_road[road_index].y = next_block_pointer->getStandingBlockY();
	/// 현재 칸 좌표를 이동한 칸으로 갱신
	standing_x = maze_road[road_index].x;
	standing_y = maze_road[road_index].y;
	standing_maze_road = road_index;
	/// 이동한 칸의 상하좌우 칸의 Neighbor 정보 갱신
	setSurroundingNeighborTypes(standing_x, standing_y, BLOCK_TYPE_EMPTY);
	/// 이동 성공 후 종료
	return 1;
}// makeMazeRoad()



int Map::canMove(int next_direction)
{
	int move_flag = 1; ///< 이동할지 이동을 취소할지 나타내는 플래그. 1이면 이동, 아니면 이동 취소

	Block* next_block_pointer = getBlockPointerByDirection(standing_x, standing_y, looking_direction, next_direction); ///< 이동할 블럭의 포인터
	int next_looking_direction = Direction::getDirectionByLooking(looking_direction, next_direction); ///< 이동할 블럭에서 보고 있을 방향
	if (next_block_pointer == nullptr)
	{
		/// 이동할 칸이 맵 밖이면 이동 취소
		move_flag = 0;
		return move_flag;
	}
	if (next_block_pointer->getBlockType() == BLOCK_TYPE_EMPTY || next_block_pointer->getBlockType() == BLOCK_TYPE_END_OF_MAP)
	{
		/// 이동할 칸이 빈 칸이거나 맵 밖일 경우 이동 취소
		move_flag = 0;
	}
	/// 이동할 칸 방향으로 2칸 위치의 칸 상태 확인
	if (next_block_pointer->getNeighborTypeByDirection(Direction::getFrontByLooking(next_looking_direction)) == BLOCK_TYPE_EMPTY ||
		next_block_pointer->getNeighborTypeByDirection(Direction::getFrontByLooking(next_looking_direction)) == BLOCK_TYPE_END_OF_MAP)
	{
		/// 빈 칸이거나 맵 밖일 경우 이동 취소
		move_flag = 0;
	}
	/// 이동할 칸의 양 옆 중 하나라도 빈 칸이라면 이동 취소
	if (next_block_pointer->getNeighborTypeByDirection(Direction::getRightByLooking(next_looking_direction)) == BLOCK_TYPE_EMPTY ||
		next_block_pointer->getNeighborTypeByDirection(Direction::getLeftByLooking(next_looking_direction)) == BLOCK_TYPE_EMPTY)
	{
		/// 둘 중 하나라도 빈 칸일 경우 이동 취소
		move_flag = 0;
	}

	return move_flag;
}



Block* Map::getBlockPointerByDirection(int standing_block_x, int standing_block_y, int looking_direction, int next_direction)
{
	int real_next_direction = Direction::getDirectionByLooking(looking_direction, next_direction);
	int next_block_x = 0;
	int next_block_y = 0;

	/// 다음 이동할 방향에 있는 블럭의 좌표 구하기
	switch (real_next_direction)
	{
		case UP:
		{
			next_block_x = standing_block_x;
			next_block_y = standing_block_y - 1;
			break;
		}
		case RIGHT:
		{
			next_block_x = standing_block_x + 1;
			next_block_y = standing_block_y;
			break;
		}
		case DOWN:
		{
			next_block_x = standing_block_x;
			next_block_y = standing_block_y + 1;
			break;
		}
		case LEFT:
		{
			next_block_x = standing_block_x - 1;
			next_block_y = standing_block_y;
			break;
		}
		default:
		{
			next_block_x = -1;
			next_block_y = -1;
			break;
		}
	}// switch

	if (next_block_x < 0 || next_block_x >= MAZE_SIZE ||
		next_block_y < 0 || next_block_y >= MAZE_SIZE)
	{
		/// 다음 방향의 좌표가 맵 크기를 벗어났을 경우 nullptr을 반환
		return nullptr;
	}

	return &maze_block[next_block_x][next_block_y];
}

void Map::setSurroundingNeighborTypes(int standing_block_x, int standing_block_y, int type)
{
	/// UP 위치의 블록이 존재할 경우
	if ((standing_block_x >= 0 && standing_block_x <= MAZE_SIZE - 1) &&
		(standing_block_y - 1>= 0 && standing_block_y - 1 <= MAZE_SIZE - 1))
	{
		/// UP 위치 블록의 NeighborType DOWN를 갱신
		maze_block[standing_block_x][standing_block_y - 1].setNeighborType(0, type, 0, 0);
	}

	/// RIGHT 위치의 블록이 존재할 경우
	if ((standing_block_x + 1 >= 0 && standing_block_x + 1 <= MAZE_SIZE - 1) &&
		(standing_block_y >= 0 && standing_block_y <= MAZE_SIZE - 1))
	{
		/// RIGHT 위치 블록의 NeighborType LEFT를 갱신
		maze_block[standing_block_x + 1][standing_block_y].setNeighborType(0, 0, type, 0);
	}

	/// DOWN 위치의 블록이 존재할 경우
	if ((standing_block_x >= 0 && standing_block_x <= MAZE_SIZE - 1) &&
		(standing_block_y + 1 >= 0 && standing_block_y + 1 <= MAZE_SIZE - 1))
	{
		/// DOWN 위치 블록의 NeighborType UP를 갱신
		maze_block[standing_block_x][standing_block_y + 1].setNeighborType(type, 0, 0, 0);
	}

	/// LEFT위치의 블록이 존재할 경우
	if ((standing_block_x - 1 >= 0 && standing_block_x - 1 <= MAZE_SIZE - 1) &&
		(standing_block_y >= 0 && standing_block_y <= MAZE_SIZE - 1))
	{
		/// LEFT 위치 블록의 NeighborType RIGHT를 갱신
		maze_block[standing_block_x - 1][standing_block_y].setNeighborType(0, 0, 0, type);
	}
}

Block* Map::getMazeBlock()
{
	return &maze_block[0][0];
}

BlockPosition* Map::getMazeRoad()
{
	return maze_road;
}

int Map::getRoadCount()
{
	return road_count;
}