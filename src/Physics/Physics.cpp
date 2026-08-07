#include "Physics.h"
#include "map.h"
#include <cmath>

void handlePlayerCollision(GameObject& obj, float& playerX, float& playerY) {
    float dx = obj.x - playerX;
    float dy = obj.y - playerY;
    float dist = sqrtf(dx * dx + dy * dy);

    // Мінімальна відстань між центром гравця та центром об'єкта
    float playerRadius = 0.4f;
    float minDist = playerRadius + obj.radius;

    if (dist < minDist && dist > 0.0001f) {
        float overlap = minDist - dist;
        float nx = dx / dist;
        float ny = dy / dist;

        // Передаємо імпульс об'єкту
        obj.vx += nx * 0.12f;
        obj.vy += ny * 0.12f;

        // Відсуваємо гравця назад, щоб він НЕ проходив наскрізь
        playerX -= nx * overlap * 0.5f;
        playerY -= ny * overlap * 0.5f;
    }
}

void handleObjectPhysics(GameObject& obj) {
    // Рух та тертя
    obj.x += obj.vx;
    obj.y += obj.vy;

    float speed = sqrtf(obj.vx * obj.vx + obj.vy * obj.vy);
    obj.rotation += speed * 5.0f;

    obj.vx *= 0.80f;
    obj.vy *= 0.80f;

    // Відскок від стін арени
    if (map[(int)obj.y * MAP_WIDTH + (int)obj.x] == '#') {
        obj.x -= obj.vx;
        obj.y -= obj.vy;
        obj.vx = -obj.vx * 0.5f;
        obj.vy = -obj.vy * 0.5f;
    }
}

void updatePhysics(GameObject& ball, GameObject& cube, float& playerX, float& playerY) {
    // 1. Обробка контакту гравця з кулею та кубом
    handlePlayerCollision(ball, playerX, playerY);
    handlePlayerCollision(cube, playerX, playerY);

    // 2. Фізика руху самих об'єктів
    handleObjectPhysics(ball);
    handleObjectPhysics(cube);

    // 3. Зіткнення між кулею та кубом
    float dx = cube.x - ball.x;
    float dy = cube.y - ball.y;
    float dist = sqrtf(dx * dx + dy * dy);
    float minDist = ball.radius + cube.radius;

    if (dist < minDist && dist > 0.0001f) {
        float overlap = minDist - dist;
        float nx = dx / dist;
        float ny = dy / dist;

        ball.x -= nx * overlap * 0.5f;
        ball.y -= ny * overlap * 0.5f;
        cube.x += nx * overlap * 0.5f;
        cube.y += ny * overlap * 0.5f;

        ball.vx -= nx * 0.1f;
        ball.vy -= ny * 0.1f;
        cube.vx += nx * 0.1f;
        cube.vy += ny * 0.1f;
    }
}
