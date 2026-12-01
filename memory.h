/*
 * ====================================================================
 *  memory.h - 모든 .c 파일이 공유하는 헤더
 * ====================================================================
 *  [1주차] 자료 구조 설계
 *    기억 1건을 담는 구조체 Memory 와 분류(GOOD/BAD), 상태(ARCHIVE/TRASH)를 정의한다.
 *    전역 데이터와 각 파일의 함수 원형(선언)을 한곳에 모아 둔다.
 *    규칙: 각 .c 파일의 맨 첫 줄에서 #include "memory.h" 를 할 것
 *          (Visual Studio 용 _CRT_SECURE_NO_WARNINGS 가 가장 먼저 정의돼야 함)
 *
 *  활용한 C 문법 / 함수
 *    - struct, typedef : 기억 1건을 하나의 자료형 Memory 로 묶음
 *    - enum : GOOD/BAD, ARCHIVE/TRASH 를 읽기 쉬운 이름으로 표현
 *    - #define 매크로 : MAX_MEMORY, DATE_LEN 등 상수, printf -> out_printf 치환
 *    - #ifndef / #define / #endif : 헤더 중복 포함 방지 (인클루드 가드)
 *    - extern : 다른 파일(data.c)에 정의된 전역 변수를 공유
 *    - 함수 원형 선언 : 파일을 나눠도 서로의 함수를 호출할 수 있게 함
 * ====================================================================
 */
#ifndef MEMORY_H
#define MEMORY_H

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

 /*
  * 출력 간격 규칙: 사용자가 답을 입력한 뒤 나오는 다음 출력(응답 또는 다음 질문)은
  * 항상 한 줄 띄우고 시작한다. (구현은 data.c 의 out_printf)
  * 이 간격이 필요 없으면 아래 두 줄을 지우면 된다.
  */
int out_printf(const char* fmt, ...);
#define printf out_printf

#define MAX_MEMORY   1000
#define DATE_LEN     11     /* "YYYY-MM-DD" + '\0' */
#define CONTENT_LEN  256
#define DATA_FILE    "memory_data.txt"

/* enum : 정수 0, 1 대신 의미 있는 이름으로 분류와 상태를 표현 */
typedef enum { TYPE_GOOD = 0, TYPE_BAD = 1 } MemoryType;
typedef enum { STATUS_ARCHIVE = 0, STATUS_TRASH = 1 } MemoryStatus;

/* 기억 1건 = 구조체 1개. 프로그램 전체가 이 구조체 배열(memories)로 동작한다. */
typedef struct {
    int          id;                   /* 고유 ID (삭제해도 재사용 안 함) */
    char         date[DATE_LEN];       /* 기록 날짜 */
    int          seq;                  /* 같은 날짜 안의 입력 순서 */
    char         content[CONTENT_LEN]; /* 기억 내용 */
    MemoryType   type;                 /* GOOD / BAD */
    MemoryStatus status;               /* ARCHIVE / TRASH */
} Memory;

/* ---- 전역 데이터 (실제 정의는 data.c) ---- */
extern Memory memories[MAX_MEMORY];
extern int    memory_count;
extern int    next_id;
extern int    happiness;

/* ---- data.c : 공통 데이터/입력 처리 (1주차) ---- */
int  load_data(void);
int  save_data(void);
int  read_int(void);
void read_line(char* buf, int size);   /* 공백 포함 한 줄 입력 */
int  ask_yes_no(const char* question); /* 1.예 2.아니오 -> 예 1 / 아니오 0 */
/* 선택지를 네모 박스로 출력. title 은 NULL 가능,
 * inline_mode 가 1 이면 선택지를 한 줄에 나란히(예: 1. 예   2. 아니오), 0 이면 줄마다 하나씩 */
void print_box(const char* title, const char* const* items, int n, int inline_mode);
int  ask_date(char* date, const char* prompt);  /* 날짜 입력(형식 검증). 성공 1 / 0 입력 취소 0 */
int  count_archive(MemoryType type);   /* 해당 분류의 ARCHIVE 상태 기억 개수 */
int  count_by_date(const char* date);  /* 해당 날짜의 기억 개수 (전체 상태 포함) */
int  find_memory(const char* date, int seq);  /* 날짜+번호로 index 찾기, 없으면 -1 */

/* ---- record.c : RECORD (2주차) ---- */
void menu_record(void);
int  is_valid_date(const char* s);   /* YYYY-MM-DD 형식 + 실제 존재하는 날짜인지 확인 */

/* ---- archive.c : GOOD / BAD ARCHIVE (2주차) ---- */
int  collect_sorted(MemoryType type, MemoryStatus status, int* idx); /* 날짜->seq 순 index 목록 */
int  show_archive(MemoryType type);   /* 목록만 출력 (출력 건수 반환) */
void menu_good_archive(void);
void menu_bad_archive(void);

/* ---- search.c : MEMORY SEARCH (3주차) ---- */
void menu_search(void);

/* ---- trash_move.c : BAD -> TRASH 이동 (3주차) ---- */
void move_bad_to_trash(void);

/* ---- trash.c : TRASH BIN 처리 (4주차) ---- */
int  show_trash(void);   /* 휴지통 목록 출력 (출력 건수 반환) */
void menu_trash(void);

/* ---- happiness.c : HAPPINESS INDEX (4주차) ---- */
void add_happiness(int delta);   /* 점수 변경은 반드시 이 함수로만 */
void menu_happiness(void);

/* ---- reset.c : 전체 초기화 ---- */
void menu_reset(void);

#endif
