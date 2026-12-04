#include "Block.h"

/**
* @file
* @brief 이 게임의 공간 단위인 블록 클래스를 구현한 소스 파일.
* @details 이 게임의 공간 단위인 블록 클래스를 구현한 소스 파일.
* @author challenjoy01
*/

void Block::setBlock(int standing_block_x, int standing_block_y)
{
	this->standing_block_y = standing_block_y;
	this->standing_block_x = standing_block_x;

	if (standing_block_x == 0)
	{
		// x가 0일 경우 왼쪽 Type을 맵 밖으로 저장
		neighbor_type.left = BLOCK_TYPE_END_OF_MAP;
	}
	if (standing_block_y == 0)
	{
		// y가 0일 경우 위쪽 Type을 맵 밖으로 저장
		neighbor_type.up = BLOCK_TYPE_END_OF_MAP;
	}
	if (standing_block_x == MAZE_SIZE - 1)
	{
		// x가 MAZE_SIZE - 1일 경우 오른쪽 Type을 맵 밖으로 저장
		neighbor_type.right = BLOCK_TYPE_END_OF_MAP;
	}
	if (standing_block_y == MAZE_SIZE - 1)
	{
		// y가 MAZE_SIZE - 1일 경우 아래쪽 Type을 맵 밖으로 저장
		neighbor_type.down = BLOCK_TYPE_END_OF_MAP;
	}

	/// 어느 구역에 있는지 저장
	setSection();
}


int Block::getStandingBlockY()
{
	return standing_block_y;
}

int Block::getStandingBlockX()
{
	return standing_block_x;
}


void Block::setBlockType(int type)
{
	this->block_type = type;
}

int Block::getBlockType()
{
	return block_type;
}



void Block::setNeighborType(int up, int down, int left, int right)
{
	int empty_count = 0;

	/// 0을 전달받지 않았다면 전달받은 Type를 저장
	if (up != 0)
	{
		this->neighbor_type.up = up;
	}
	if (down != 0)
	{
		this->neighbor_type.down = down;
	}
	if (left != 0)
	{
		this->neighbor_type.left = left;
	}
	if (right != 0)
	{
		this->neighbor_type.right = right;
	}

	/// 상하좌우가 빈 칸인지 검사하고 빈 칸일 경우 count에 추가
	if (this->neighbor_type.up == BLOCK_TYPE_EMPTY)
	{
		empty_count++;
	}
	if (this->neighbor_type.down == BLOCK_TYPE_EMPTY)
	{
		empty_count++;
	}
	if (this->neighbor_type.left == BLOCK_TYPE_EMPTY)
	{
		empty_count++;
	}
	if (this->neighbor_type.right == BLOCK_TYPE_EMPTY)
	{
		empty_count++;
	}

	/// 계산한 count 적용
	this->neighbor_type.empty_count = empty_count;
}

const NeighborBlockType& Block::getNeighborType()
{
	return this->neighbor_type;
}

int Block::getNeighborTypeByDirection(int direction)
{
	switch (direction)
	{
		case FRONT:
		{
			return getNeighborType().up;
		}
		case RIGHT:
		{
			return getNeighborType().right;
		}
		case BACK:
		{
			return getNeighborType().down;
		}
		case LEFT:
		{
			return getNeighborType().left;
		}
		default:
		{
			return -1;
		}
	}
}
