#include "ball.h"
#include "GameState.h"
#include "sgg/graphics.h"
#include <cmath>
#include <iostream>


Ball::Ball(GameState* state, float x, float y, float radius, float speed)
    : GameObject(state, "Ball"), m_x(x), m_y(y), m_radius(radius), m_dx(0.0f), m_dy(0.0f), m_speed(speed) {
    m_active = false; // η μπαλα ενεργοποιειται οταν ξεκινησει νεο παιχνιδι
}


void Ball::update(float dt) {
    // ���� ������ 
    m_x += m_dx * m_speed * dt;
    m_y += m_dy * m_speed * dt;

    // ��������� ��� ���������
    if (m_y - m_radius < 0 || m_y + m_radius > 600) {
        m_dy = -m_dy; // ��������� ������� ���������
    }

    // collision check for the first paddle 
    Paddle* paddle1 = m_state->getPaddle1();
    if (m_x - m_radius < paddle1->getX() + paddle1->getWidth() &&
        m_y > paddle1->getY() &&
        m_y < paddle1->getY() + paddle1->getHeight()) {
        m_dx = std::abs(m_dx); 
        graphics::playSound("assets/audio/pong.wav", 0.8f);
    }

    // collision check for the second paddle
    Paddle* paddle2 = m_state->getPaddle2();
    if (m_x + m_radius > paddle2->getX() &&
        m_y > paddle2->getY() &&
        m_y < paddle2->getY() + paddle2->getHeight()) {
        m_dx = -std::abs(m_dx); 
        graphics::playSound("assets/audio/pong.wav", 0.8f);

    }

    // ��������� ������ ��� ���������� 
    if (m_x - m_radius < 0) {
        m_state->increaseScore2();
        graphics::playSound("assets/audio/win.wav", 0.8f);
        m_state->resetGame();
    }
    if (m_x + m_radius > 800) {
        m_state->increaseScore1();
        graphics::playSound("assets/audio/win.wav", 0.8f);
        m_state->resetGame();
    }

}


void Ball::draw() {
    if (!isActive()) return;  

    graphics::Brush brush;
    brush.fill_color[0] = 1.0f; // �����
    brush.fill_color[1] = 1.0f;
    brush.fill_color[2] = 1.0f;
    brush.outline_opacity = 0.0f;

    graphics::drawDisk(m_x, m_y, m_radius, brush);
}

void Ball::reset() {
    m_x = 400; 
    m_y = 300; 
    m_dx = (rand() % 2 == 0 ? 1.0f : -1.0f); // ������ � �������� ������ 
    m_dy = (rand() % 2 == 0 ? 0.5f : -0.5f); // ������ Y �������� ������


    float length = std::sqrt(m_dx * m_dx + m_dy * m_dy);
    m_dx /= length;
    m_dy /= length;
}

