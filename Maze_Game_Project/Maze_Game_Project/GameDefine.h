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


/// 아이템 종류 정의
#define ITME_TYPE 0								/// 빈 아이템 타입
#define ITEM_TYPE_ATTACK 1						/// 공격력 증가
#define ITEM_TYPE_HP 2							/// HP 회복
#define ITEM_TYPE_SPEED 3						/// 속도 증가
#define ITEM_TYPE_LIFE 4						/// 목숨 추가
#define ITEM_TYPE_SKILL_BREAK_BLOCK 5			/// 벽 부수기 스킬
#define ITEM_TYPE_SKILL_RANDOM_TELEPORT 6		/// 랜덤 텔레포트



/// 아이템 종류 개수 정의(종류 추가했으면 갱신할 것)
#define ITMP_TYPE_COUNT 6