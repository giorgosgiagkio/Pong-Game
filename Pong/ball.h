#pragma once
#include "GameObject.h"

class Ball : public GameObject {
private:
    float m_x, m_y;
    float m_radius;
    float m_dx, m_dy;
    float m_speed;

public:
    Ball(GameState* state, float x, float y, float radius, float speed);

    void update(float dt) override;
    void draw() override;
    void reset();
};



