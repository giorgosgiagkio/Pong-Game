#include "Paddle.h"
#include "sgg/graphics.h"
#include <iostream>

Paddle::Paddle(GameState* state, float x, float y, float width, float height, float speed, const std::string& texture)
    : GameObject(state, "Paddle"), m_x(x), m_y(y), m_width(width), m_height(height), m_speed(speed), m_texture(texture) {
}

void Paddle::update(float dt) { // ανανεωση ρακετων 
    if (m_y < 0) m_y = 0;
    if (m_y + m_height > 600) m_y = 600 - m_height;
}

void Paddle::draw() { //εμφανιση ρακετας 
    graphics::Brush brush;
    brush.texture = m_texture; 
    brush.outline_opacity = 0.0f;

    graphics::drawRect(m_x + m_width / 2, m_y + m_height / 2, m_width, m_height, brush);
}

void Paddle::setPosition(float x, float y) { //θεση ρακετας 
    m_x = x;
    m_y = y;
}

void Paddle::moveUp(float dt) { //ταχητυτα ρακετας 
    m_y -= m_speed * dt;
    if (m_y < 0) m_y = 0;
}

void Paddle::moveDown(float dt) { //ταχυτητα ρακετας 
    m_y += m_speed * dt;
    if (m_y + m_height > 600) m_y = 600 - m_height;
}







