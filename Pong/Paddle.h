#pragma once
#include "GameObject.h"

class Paddle : public GameObject {
private:
    float m_x, m_y;
    float m_width, m_height;
    float m_speed;
    std::string m_texture; 

public:
    Paddle(GameState* state, float x, float y, float width, float height, float speed, const std::string& texture);

    void update(float dt) override;
    void draw() override;

    void moveUp(float dt);
    void moveDown(float dt);
    void setPosition(float x, float y);

    float getX() const { return m_x; }
    float getY() const { return m_y; }
    float getWidth() const { return m_width; }
    float getHeight() const { return m_height; }
};

