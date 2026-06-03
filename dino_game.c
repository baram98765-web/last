#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define SCREEN_WIDTH 40
#define GROUND_Y 12

int playerY = GROUND_Y;
int jumpState = 0; // 0: 바닥, 1: 점프 중, 2: 하강 중
int jumpHeight = 0;
int obstacleX = SCREEN_WIDTH - 2;
int score = 0;
int isGameOver = 0;

// 화면 깜빡임을 줄이기 위해 커서 위치를 제어하는 C언어 함수
void gotoxy(int x, int y) {
    COORD pos = { x, y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// 화면을 그리는 함수
void Draw() {
    gotoxy(0, 0);
    
    for (int y = 0; y <= GROUND_Y + 2; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            if (y == playerY && x == 5) {
                printf("O"); // 플레이어 캐릭터 (공룡 역할)
            } else if (y == GROUND_Y && x == obstacleX) {
                printf("X"); // 다가오는 장애물
            } else if (y == GROUND_Y + 1) {
                printf("="); // 바닥선
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("\nSCORE: %d\n", score);
    printf("[ SPACEBAR ] 키를 누르면 점프합니다!\n");
}

// 키보드 입력을 확인하는 함수
void Input() {
    if (_kbhit()) {
        if (_getch() == 32) { // 32는 스페이스바의 아스키코드 값입니다.
            if (jumpState == 0) {
                jumpState = 1; // 점프 상태로 변경
            }
        }
    }
}

// 게임의 물리 로직을 처리하는 함수
void Logic() {
    // 점프 높이 계산 로직
    if (jumpState == 1) {
        jumpHeight++;
        playerY = GROUND_Y - jumpHeight;
        if (jumpHeight >= 4) jumpState = 2; // 최고 높이(4)에 도달하면 하강
    } else if (jumpState == 2) {
        jumpHeight--;
        playerY = GROUND_Y - jumpHeight;
        if (jumpHeight <= 0) {
            playerY = GROUND_Y;
            jumpState = 0; // 바닥에 착지
        }
    }

    // 장애물을 왼쪽으로 한 칸씩 이동
    obstacleX--;
    if (obstacleX < 0) {
        obstacleX = SCREEN_WIDTH - 2; // 화면 오른쪽 끝에서 재생성
        score += 10; // 무사히 피하면 10점 획득
    }

    // 충돌 체크 (플레이어 위치와 장애물 위치가 겹쳤을 때)
    if (obstacleX == 5 && playerY == GROUND_Y) {
        isGameOver = 1; // 게임 오버
    }
}

int main() {
    // 콘솔창의 깜빡이는 커서를 숨겨주는 설정
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info; info.dwSize = 100; info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);

    // 게임 루프: 게임이 끝날 때까지 반복 실행
    while (!isGameOver) {
        Draw();   // 1. 화면 그리기
        Input();  // 2. 키 입력 받기
        Logic();  // 3. 로직 처리하기
        Sleep(40); // 4. 게임 속도 조절 (밀리초 단위)
    }

    // 게임이 끝난 후 화면 정리
    system("cls");
    printf("==================================\n");
    printf("            GAME OVER!            \n");
    printf("==================================\n");
    printf("  최종 점수: %d 점 축하합니다!\n", score);
    printf("==================================\n");
    
    return 0;
}
