#include <ncurses.h>
#include <vector>
#include <string>
#include <cmath>
#include <thread>
#include <chrono>

#include "map.h"
#include "Physics.h"

const int SCREEN_WIDTH = 80;
const int SCREEN_HEIGHT = 25;

void drawSprite(const GameObject& obj, char texture, int colorPair, float playerX, float playerY, float playerA, float fov, float depth, const std::vector<float>& zBuffer, bool isCube) {
    float vecX = obj.x - playerX;
    float vecY = obj.y - playerY;

    // 1. Перпендикулярна відстань (усуває Fish-Eye та зменшення при підході під кутом)
    float perpDist = vecX * sinf(playerA) + vecY * cosf(playerA);

    // Якщо об'єкт позаду гравця — не рендеримо
    if (perpDist <= 0.2f) return;

    // 2. Кут відносно напрямку погляду
    float angle = atan2f(vecY, vecX) - (playerA - 1.5708f);
    while (angle < -3.14159f) angle += 6.28318f;
    while (angle > 3.14159f) angle -= 6.28318f;

    bool isVisible = fabsf(angle) < (fov / 2.0f) + 0.3f;

    if (isVisible && perpDist < depth) {
        int screenX = (0.5f * (angle / (fov / 2.0f)) + 0.5f) * SCREEN_WIDTH;
        
        // Використовуємо perpDist замість евклідової відстані!
        int screenHeight = SCREEN_HEIGHT / perpDist;
        int ceiling = (SCREEN_HEIGHT / 2.0f) + (SCREEN_HEIGHT / (2.0f * perpDist)) - screenHeight;

        int radiusX = screenHeight / 2;
        int radiusY = screenHeight / 2;

        attron(COLOR_PAIR(colorPair));
        for (int bx = -radiusX; bx <= radiusX; bx++) {
            for (int by = -radiusY; by <= radiusY; by++) {
                bool renderPixel = false;
                if (isCube) {
                    renderPixel = true; 
                } else {
                    renderPixel = (bx * bx + by * by) <= (radiusX * radiusY); 
                }

                if (renderPixel) {
                    int drawX = screenX + bx;
                    int drawY = ceiling + radiusY + by;

                    if (drawX >= 0 && drawX < SCREEN_WIDTH && drawY >= 0 && drawY < SCREEN_HEIGHT) {
                        // Перевіряємо Z-Buffer, щоб об'єкт перекривався стінами правильно
                        if (perpDist < zBuffer[drawX]) {
                            mvaddch(drawY, drawX, texture);
                        }
                    }
                }
            }
        }
        attroff(COLOR_PAIR(colorPair));
    }
}

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    start_color();

    init_pair(1, COLOR_WHITE, COLOR_BLACK);  // Стіни
    init_pair(2, COLOR_YELLOW, COLOR_BLACK); // Куля
    init_pair(3, COLOR_GREEN, COLOR_BLACK);  // Трава
    init_pair(4, COLOR_CYAN, COLOR_BLACK);    // Куб

    float playerX = 8.0f;
    float playerY = 8.0f;
    float playerA = 0.0f;
    float fov = 3.14159f / 3.0f;
    float depth = 16.0f;

    GameObject ball{5.0f, 5.0f};
    GameObject cube{10.0f, 10.0f};

    char ballTextures[4] = {'O', '@', '0', 'o'};

    while (true) {
        // 1. Керування
        int ch = getch();
        if (ch == 'a' || ch == 'A') playerA -= 0.1f;
        if (ch == 'd' || ch == 'D') playerA += 0.1f;

        float moveX = 0.0f;
        float moveY = 0.0f;

        if (ch == 'w' || ch == 'W') {
            moveX = sinf(playerA) * 0.2f;
            moveY = cosf(playerA) * 0.2f;
        }
        if (ch == 's' || ch == 'S') {
            moveX = -sinf(playerA) * 0.2f;
            moveY = -cosf(playerA) * 0.2f;
        }
        if (ch == 'q' || ch == 'Q') break;

        if (map[(int)(playerY + moveY) * MAP_WIDTH + (int)(playerX + moveX)] != '#') {
            playerX += moveX;
            playerY += moveY;
        }

        // 2. Фізика
        updatePhysics(ball, cube, playerX, playerY);

        clear();

        // 3. Рендеринг арени
        std::vector<float> zBuffer(SCREEN_WIDTH, depth);

        for (int x = 0; x < SCREEN_WIDTH; x++) {
            float rayAngle = (playerA - fov / 2.0f) + ((float)x / (float)SCREEN_WIDTH) * fov;
            float distanceToWall = 0.0f;
            bool hitWall = false;

            float eyeX = sinf(rayAngle);
            float eyeY = cosf(rayAngle);

            while (!hitWall && distanceToWall < depth) {
                distanceToWall += 0.05f;

                int testX = (int)(playerX + eyeX * distanceToWall);
                int testY = (int)(playerY + eyeY * distanceToWall);

                if (testX < 0 || testX >= MAP_WIDTH || testY < 0 || testY >= MAP_HEIGHT) {
                    hitWall = true;
                    distanceToWall = depth;
                } else if (map[testY * MAP_WIDTH + testX] == '#') {
                    hitWall = true;
                }
            }

            zBuffer[x] = distanceToWall;

            int ceiling = (float)(SCREEN_HEIGHT / 2.0f) - SCREEN_HEIGHT / ((float)distanceToWall);
            int floor = SCREEN_HEIGHT - ceiling;

            char wallShade = '#';
            if (distanceToWall > depth / 2.0f) wallShade = '.';

            for (int y = 0; y < SCREEN_HEIGHT; y++) {
                if (y < ceiling) {
                    mvaddch(y, x, ' '); 
                } else if (y >= ceiling && y <= floor) {
                    attron(COLOR_PAIR(1));
                    mvaddch(y, x, wallShade);
                    attroff(COLOR_PAIR(1));
                } else {
                    attron(COLOR_PAIR(3));
                    float b = 1.0f - (((float)y - SCREEN_HEIGHT / 2.0f) / ((float)SCREEN_HEIGHT / 2.0f));
                    if (b < 0.25)      mvaddch(y, x, 'w');
                    else if (b < 0.5)  mvaddch(y, x, 'v');
                    else if (b < 0.75) mvaddch(y, x, '.');
                    else               mvaddch(y, x, ' ');
                    attroff(COLOR_PAIR(3));
                }
            }
        }

        // 4. Малювання Кулі та Куба
        char currentBallChar = ballTextures[(int)ball.rotation % 4];
        drawSprite(ball, currentBallChar, 2, playerX, playerY, playerA, fov, depth, zBuffer, false);
        drawSprite(cube, '#', 4, playerX, playerY, playerA, fov, depth, zBuffer, true);

        mvprintw(0, 0, "W/S - Рух | A/D - Поворот | Q - Вихід");
        refresh();

        std::this_thread::sleep_for(std::chrono::milliseconds(33));
    }

    endwin();
    return 0;
}
