#ifndef PHYSICS_H
#define PHYSICS_H

struct GameObject {
    float x;
    float y;
    float vx = 0.0f;
    float vy = 0.0f;
    float radius = 0.5f;
    float rotation = 0.0f;
};

void updatePhysics(GameObject& ball, GameObject& cube, float& playerX, float& playerY);

#endif
