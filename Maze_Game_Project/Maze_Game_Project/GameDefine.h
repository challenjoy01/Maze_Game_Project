#pragma once

/**
* @file 공유해야 하는 상수 매크로들을 선언해 놓은 헤더 파일.
* @details 공유해야 하는 상수 매크로들을 선언해 놓은 헤더 파일.
* @author challenjoy01
*/

#define MAZE_SIZE 30 ///< 미로의 크기. 한 면당 개수이며, 단위는 Block이다.

/// 아래 두 상수는 무조건 미로 한 변의 약수여야 합니다.
#define VISIBLE_BLOCK_COLS 15 ///< 화면에 보일 블록의 가로 개수
#define VISIBLE_BLOCK_ROWS 10 ///< 화면에 보일 블록의 세로 개수
