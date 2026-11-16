#include "Block.h"

/**
* @file
* @brief 이 게임의 공간 단위인 블록 클래스를 구현한 소스 파일.
* @details 이 게임의 공간 단위인 블록 클래스를 구현한 소스 파일.
* @author challenjoy01
*/

Block::Block(int row, int col)
{
	this->row = row;
	this->col = col;
}


int Block::getRow()
{
	return row;
}

int Block::getCol()
{
	return col;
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
	if (up == BLOCK_TYPE_EMPTY)
	{
		empty_count++;
	}
	if (down == BLOCK_TYPE_EMPTY)
	{
		empty_count++;
	}
	if (left == BLOCK_TYPE_EMPTY)
	{
		empty_count++;
	}
	if (right == BLOCK_TYPE_EMPTY)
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
