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

