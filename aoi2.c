#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15

// Macでキー入力を即座に読み取るための設定関数
int kbhit(void) {
    struct termios oldt, newt;
    int ch, oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) { ungetc(ch, stdin); return 1; }
    return 0;
}

int main() {
    int x[100], y[100]; // 蛇の体の座標
    int length = 3;     // 蛇の長さ
    int foodX, foodY;   // エサの座標
    int dx = 1, dy = 0; // 移動方向
    int score = 0;

    srand(time(NULL));
    for(int i=0; i<length; i++) { x[i] = 10 - i; y[i] = 5; }
    foodX = rand() % (WIDTH-2) + 1;
    foodY = rand() % (HEIGHT-2) + 1;

    while(1) {
        // 1. 入力処理
        if(kbhit()) {
            char c = getchar();
            if(c == 'w' && dy == 0) { dx = 0; dy = -1; }
            else if(c == 's' && dy == 0) { dx = 0; dy = 1; }
            else if(c == 'a' && dx == 0) { dx = -1; dy = 0; }
            else if(c == 'd' && dx == 0) { dx = 1; dy = 0; }
            else if(c == 'q') break;
        }

        // 2. 移動処理
        int nextX = x[0] + dx;
        int nextY = y[0] + dy;

        // 壁判定・自分への衝突判定
        if(nextX <= 0 || nextX >= WIDTH-1 || nextY <= 0 || nextY >= HEIGHT-1) break;
        for(int i=0; i<length; i++) if(x[i] == nextX && y[i] == nextY) goto end;

        // 体をずらす
        for(int i = length-1; i > 0; i--) { x[i] = x[i-1]; y[i] = y[i-1]; }
        x[0] = nextX; y[0] = nextY;

        // エサ判定
        if(x[0] == foodX && y[0] == foodY) {
            score += 10;
            length++;
            foodX = rand() % (WIDTH-2) + 1;
            foodY = rand() % (HEIGHT-2) + 1;
        }

        // 3. 描画処理
        printf("\033[H\033[J"); // 画面クリア
        printf("Score: %d  (WASD to Move, Q to Quit)\n", score);
        for(int j=0; j<HEIGHT; j++) {
            for(int i=0; i<WIDTH; i++) {
                int isBody = 0;
                for(int k=0; k<length; k++) if(x[k] == i && y[k] == j) isBody = 1;
                
                if(i == 0 || i == WIDTH-1 || j == 0 || j == HEIGHT-1) printf("#"); // 壁
                else if(isBody) printf("\033[1;32mO\033[0m"); // 蛇の体
                else if(i == foodX && j == foodY) printf("\033[1;31m*\033[0m"); // エサ
                else printf(" ");
            }
            printf("\n");
        }
        usleep(150000); // 速度調整（150ms）
    }

end:
    printf("\nGAME OVER! Score: %d\n", score);
    return 0;
}