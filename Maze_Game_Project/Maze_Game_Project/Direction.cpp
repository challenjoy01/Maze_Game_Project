#include "Direction.h"

/**
* @file
* @brief 보고 있는 방향과 실제 방향에 대한 처리 담당 클래스를 구현한 소스 파일.
* @details 보고 있는 방향과 실제 방향에 대한 처리 담당 클래스를 구현한 소스 파일.
* @author challenjoy01
*/

int Direction::getFrontByLooking(int looking_direction)
{
	/// 보고 있는 방향이 실제 화면 기준 어느 방향인지 반환
	switch (looking_direction)
	{
		case UP:
		{
			return UP;
		}
		case RIGHT:
		{
			return RIGHT;
		}
		case DOWN:
		{
			return DOWN;
		}
		case LEFT:
		{
			return LEFT;
		}
		default:
		{
			return -1;
		}
	}// switch
	return -1;
}

int Direction::getRightByLooking(int looking_direction)
{
	/// 보고 있는 방향이 실제 화면 기준 어느 방향인지 반환
	switch (looking_direction)
	{
		case UP:
		{
			return RIGHT;
		}
		case RIGHT:
		{
			return DOWN;
		}
		case DOWN:
		{
			return LEFT;
		}
		case LEFT:
		{
			return UP;
		}
		default:
		{
			return -1;
		}
	}// switch
	return -1;
}

int Direction::getBackByLooking(int looking_direction)
{
	/// 보고 있는 방향이 실제 화면 기준 어느 방향인지 반환
	switch (looking_direction)
	{
		case UP:
		{
			return DOWN;
		}
		case RIGHT:
		{
			return LEFT;
		}
		case DOWN:
		{
			return UP;
		}
		case LEFT:
		{
			return RIGHT;
		}
		default:
		{
			return -1;
		}
	}// switch
	return -1;
}

int Direction::getLeftByLooking(int looking_direction)
{
	/// 보고 있는 방향이 실제 화면 기준 어느 방향인지 반환
	switch (looking_direction)
	{
		case UP:
		{
			return LEFT;
		}
		case RIGHT:
		{
			return UP;
		}
		case DOWN:
		{
			return RIGHT;
		}
		case LEFT:
		{
			return DOWN;
		}
		default:
		{
			return -1;
		}
	}// switch
	return -1;
}

int Direction::getDirectionByLooking(int looking_direction, int next_direction)
{
	switch (next_direction)
	{
		case FRONT:
		{
			return getFrontByLooking(looking_direction);
		}
		case RIGHT:
		{
			return getRightByLooking(looking_direction);;
		}
		case BACK:
		{
			return getBackByLooking(looking_direction);
		}
		case LEFT:
		{
			return getLeftByLooking(looking_direction);
		}
		default:
		{
			return -1;
		}
	}
	return -1;
}

int Direction::getLookingByDirection(int real_direction, int looking_direction)
{
	
	
	for (int direction = 0; direction < 4; direction++)
	{
		switch (direction)
		{
			case FRONT:
			{
				if (getFrontByLooking(looking_direction) == real_direction)
				{
					return direction;
				}
				break;
			}
			case RIGHT:
			{
				if (getRightByLooking(looking_direction) == real_direction)
				{
					return direction;
				}
				break;
			}
			case BACK:
			{	
				if (getBackByLooking(looking_direction) == real_direction)
				{
					return direction;
				}
				break;
			}
			case LEFT:
			{
				if (getLeftByLooking(looking_direction) == real_direction)
				{
					return direction;
				}
				break;
			}
			default:
			{
				return -1;
			}
		}
	}
	return -1;
}


POINT Direction::getPointByDirection(POINT standing_point, int direction)
{
	POINT direction_point = standing_point;
	switch (direction)
	{
		case UP:
		{
			direction_point.x = standing_point.x;
			direction_point.y = standing_point.y - 1;
		}
		break;
		case RIGHT:
		{
			direction_point.x = standing_point.x + 1;
			direction_point.y = standing_point.y;
		}
		break;
		case DOWN:
		{
			direction_point.x = standing_point.x;
			direction_point.y = standing_point.y + 1;
		}
		break;
		case LEFT:
		{
			direction_point.x = standing_point.x - 1;
			direction_point.y = standing_point.y;
		}
		break;
		case CENTER:
		{
			direction_point.x = standing_point.x;
			direction_point.y = standing_point.y;
		}
		break;
	}

	return direction_point;
}
