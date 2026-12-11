#pragma once

#include "Paddle.h"
#include "ball.h"
#include <vector>

class GameObject;

class GameState {
private:
    // �������,�����.
    Paddle* m_paddle1;
    Paddle* m_paddle2;
    Ball* m_ball;

    // ����� ����������� ������������ ���������� 
    std::vector<GameObject*> m_objects;
    bool m_initialMenu;  // �������� ����� 

    // ���������� 
    bool m_isPaused;
    bool m_isGameOver;
    bool m_showMenu;
    int m_score1;
    int m_score2;


public:
    GameState();
    ~GameState();

    // ������� 
    void togglePause();
    bool isPaused() const;
    void addObject(GameObject* obj);
    void update(float dt);
    void draw();
    void showMenu(bool show, bool initial);


    // ���������� �����
    void drawMenu(); // ������� ��� ��� �������� ��� �����
    void handleMenuInput(); // ������� ��� ��� ����������� ������� ��� �����
    void startNewGame(); // ������� ��� �������� ���� ����������
    void showMenu(bool show); // ������� ��� ��� ������������ � �������������� ��� �����
    void exitGame(); // ������� ��� ����� ��� �� ��������

    // ��������� ��� ��� ���������
    void resetGame();



    // ��������� ����
    void increaseScore1();
    void increaseScore2();

    Paddle* getPaddle1() const;
    Paddle* getPaddle2() const;

};
