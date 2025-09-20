#include <stdio.h>
#include <math.h>
#include <Windows.h>

#define PI 3.14159226535897

void moveCursor(int x, int y)
{
    printf("\x1b[%d;%dH", y, x);
}

//매개변수 isExploded
//0: 폭발전 폭탄
//1: 폭발함
void printBomb(int isExploded)
{
    //폭탄은 항상 7칸
    if (isExploded)
    {
        printf("\x1b[A^^^^^^^");
        printf("\x1b[B\x1b[7D!!BAM!!");
        printf("\x1b[B\x1b[7D^^^^^^^");
    }
    else
        printf("(  b  )");
}

int main()
{
    // 시작 위치 (불꽃 *)
    int starX = 14, starY = 9;
    moveCursor(starX, starY);
    printf("*");
    fflush(stdout);

    // 폭탄 위치
    int bombX = 1, bombY = 3;

    // 나선 방향: ↓ → ↑ ←
    int dx[4] = { 0, 1, 0, -1 };
    int dy[4] = { 1, 0, -1, 0 };

    // 심지 경로 좌표 저장
    int pathX[2000], pathY[2000];
    int len = 0;

    int x = starX, y = starY;
    pathX[len] = x;
    pathY[len] = y;
    len++;

    int stepLen = 2;   // 첫 이동 길이
    int dir = 0;       // 0=↓

    // 12번 반복 (나선 생성)
    for (int turn = 0; turn < 12; turn++) {
        for (int s = 0; s < stepLen; s++) {
            x += dx[dir];
            y += dy[dir];

            pathX[len] = x;
            pathY[len] = y;
            len++;

            // 현재 심지 그리기
            moveCursor(x, y);
            printf("#");
            fflush(stdout);
            Sleep(120);  // 심지 생성 속도
        }
        dir = (dir + 1) % 4;   // 방향 회전
        if (turn % 2 == 1) {
            stepLen += 2;      // 두 방향마다 길이 증가
        }
    }

    // 심지 생성 완료 후 폭탄 출력
    moveCursor(bombX, bombY);
    printBomb(0);
    fflush(stdout);
    Sleep(300);  // 폭탄 등장 딜레이

    // 심지 #와 *를 순서대로 지우면서 폭탄까지 연결
    for (int i = 0; i < len; i++)
    {
        moveCursor(pathX[i], pathY[i]);
        printf(" ");  // 지나간 심지 지우기
        fflush(stdout);
        Sleep(120);   // 심지 소멸 속도
    }

    // 마지막 폭발
    moveCursor(bombX, bombY);
    printBomb(1);
    moveCursor(10, 20);
    return 0;
}