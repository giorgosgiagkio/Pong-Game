#include "GameState.h"
#include "GameObject.h"
#include "sgg/graphics.h"
#include <iostream>

GameState::GameState()
    : m_paddle1(nullptr), m_paddle2(nullptr), m_ball(nullptr),
      m_initialMenu(true), m_isPaused(false), m_isGameOver(false), m_showMenu(true),
      m_score1(0), m_score2(0) {}

GameState::~GameState() {
    for (auto obj : m_objects) {
        delete obj;
    }
    m_objects.clear();
}

Paddle* GameState::getPaddle1() const {
    return m_paddle1;
}

Paddle* GameState::getPaddle2() const {
    return m_paddle2;
}

void GameState::showMenu(bool show, bool initial) {
    m_showMenu = show;
    m_initialMenu = initial;
}



void GameState::handleMenuInput() {
    if (graphics::getKeyState(graphics::SCANCODE_1)) {
        startNewGame();
    }
    else if (graphics::getKeyState(graphics::SCANCODE_2)) {
        exitGame();
    }
}


void GameState::startNewGame() {
    m_score1 = 0;
    m_score2 = 0;
    m_showMenu = false;  // �������� �����
    m_isPaused = false;  // ��������� ��� ���������� ������


    // ������������ ��� ������
    if (m_ball) {
        m_ball->setActive(true);
    }

    resetGame();  // ��������� ������
}

void GameState::exitGame() {
    graphics::destroyWindow();  // �������� ���������
}


void GameState::togglePause() {
    m_isPaused = !m_isPaused;
}

bool GameState::isPaused() const {
    return m_isPaused;
}

void GameState::addObject(GameObject* obj) {
    m_objects.push_back(obj);

    if (dynamic_cast<Paddle*>(obj) && !m_paddle1) {
        m_paddle1 = dynamic_cast<Paddle*>(obj);
    } else if (dynamic_cast<Paddle*>(obj)) {
        m_paddle2 = dynamic_cast<Paddle*>(obj);
    } else if (dynamic_cast<Ball*>(obj)) {
        m_ball = dynamic_cast<Ball*>(obj);
    }
}
void GameState::showMenu(bool show) {
    m_showMenu = show;
}


void GameState::update(float dt) {
    if (m_showMenu) {
        handleMenuInput();
        return;
    }


    if (m_isPaused) {
        if (graphics::getKeyState(graphics::SCANCODE_C)) {
            m_isPaused = false;  // �������� ��� ����������
        }
        else if (graphics::getKeyState(graphics::SCANCODE_M)) {
            m_isPaused = false;
            m_showMenu = true;  // ��������� ��� ������ �����
        }
        else if (graphics::getKeyState(graphics::SCANCODE_E)) {
            exitGame();  // ������ ��� �� ��������
        }
        return;
    }




    for (auto obj : m_objects) {
        if (obj->isActive()) {
            obj->update(dt);
        }
    }
    if (m_score1 >= 10 || m_score2 >= 10) {
        showMenu(true, false);  // �������� ����� ����� �����������
    }
}


void GameState::draw() {
    graphics::Brush br;
    br.texture = "assets/pongpong.png";
    br.outline_opacity = 0.0f;

    graphics::drawRect(400, 300, 800, 600, br);

    for (auto obj : m_objects) {
        if (obj->isActive()) {
            obj->draw();
        }
    }

    // ����� ��� Arial
    graphics::setFont("assets/arial.ttf");

    graphics::Brush text_brush;
    
    text_brush.outline_opacity = 0.0f;

    std::string score_text =  "                      "+std::to_string(m_score1);
    std::string score_text1 = "                               " + std::to_string(m_score2);

   
    if (m_isPaused && !m_showMenu) { // �������� ��������� �� ��������� ������ ��� �������� P
        graphics::drawText(10, 50, 40, "Paused press:", text_brush);
        graphics::drawText(10, 70, 20, "C - Continue Game", text_brush);
        graphics::drawText(10, 90, 20, "M - Return to Menu", text_brush);
        graphics::drawText(10, 110, 20, "E - Exit Game", text_brush);
    }


    graphics::drawText(250, 50, 30, score_text1, text_brush);
    graphics::drawText(250, 50, 30, score_text, text_brush);
    if (!m_showMenu) return;
    if (m_initialMenu) { //������ �������������� ���������� 
        graphics::drawText(10, 50, 30, "Welcome to Pong Game ", br);
    }

    graphics::drawText(10, 75, 20, "1. New Game", br);
    graphics::drawText(10, 95, 20, "2. Exit", br);




    if (m_score1 >= 10 || m_score2 >= 10) { // ���� ���������� ����� �� 10 ������� 
        graphics::setFont("assets/arial.ttf");
        graphics::Brush game_over_brush;
        game_over_brush.fill_color[0] = 1.0f;
        game_over_brush.fill_color[1] = 0.0f;
        game_over_brush.fill_color[2] = 0.0f;
        graphics::drawText(300, 300, 35, (m_score1 > m_score2 ? "Player 1 Wins!" : "Player 2 Wins!"), game_over_brush);
    }
}

void GameState::resetGame() { // ��������������� ������ ��� ������� ���� ��� ��������� ���������� 
    if (m_ball) {
        m_ball->reset();
    }
    if (m_paddle1) {
        m_paddle1->setPosition(50, 250);
    }
    if (m_paddle2) {
        m_paddle2->setPosition(730, 250);
    }
}

void GameState::increaseScore1() { //������ ���� ������ 1 
    m_score1++;
    resetGame();
}

void GameState::increaseScore2() { //������ ���� ������ 2
    m_score2++;
    resetGame();
}

