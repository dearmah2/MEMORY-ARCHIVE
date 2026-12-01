#include "memory.h"

/*
 * ====================================================================
 *  main.c - 프로그램 진입점
 * ====================================================================
 *  [1주차] 메인 메뉴
 *    프로그램 시작 시 저장 파일을 불러오고, 메뉴를 반복해서 보여 준다.
 *    선택한 번호에 따라 각 기능(RECORD, ARCHIVE, SEARCH, TRASH ...)을 호출한다.
 *    종료할 때는 저장 후 빠져나간다.
 *
 *  활용한 C 문법 / 함수
 *    - while 반복문 + switch-case : 메뉴 선택 처리
 *    - static const char* const 배열 : 메뉴 문구 목록
 *    - 함수 분리 : 기능마다 menu_xxx() 로 나누어 main 을 짧게 유지
 * ====================================================================
 */

/* 메인 메뉴 출력 (문자열 배열을 print_box 로 네모 박스에 출력) */
static void print_menu(void)
{
    static const char* const items[] = {
        "1. RECORD", "2. GOOD ARCHIVE", "3. BAD ARCHIVE", "4. MEMORY SEARCH",
        "5. TRASH BIN", "6. HAPPINESS INDEX", "7. RESET ALL", "0. EXIT"
    };
    printf("\n");
    print_box("MEMORY ARCHIVE", items, 8, 0);
    printf("선택 > ");
}

/* 프로그램 시작 -> 데이터 불러오기 -> 메뉴 반복 -> 저장 후 종료 */
int main(void)
{
    load_data();

    int running = 1;
    while (running) {
        print_menu();
        switch (read_int()) {
        case 1: menu_record();       break;
        case 2: menu_good_archive(); break;
        case 3: menu_bad_archive();  break;
        case 4: menu_search();       break;
        case 5: menu_trash();        break;
        case 6: menu_happiness();    break;
        case 7: menu_reset();        break;
        case 0:
            save_data();
            printf("저장 후 종료합니다.\n");
            running = 0;
            break;
        default:
            printf("\n[알림] 0~7 사이의 번호를 입력해 주세요.\n");
        }
    }
    return 0;
}
