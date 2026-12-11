#pragma once
#include <string>

class GameState;

class GameObject {
 
protected:
    static int m_next_id;
    GameState* m_state;
    std::string m_name;
    int m_id;
    bool m_active;

public:
    GameObject(GameState* state, const std::string& name);
    virtual ~GameObject();

    virtual void update(float dt) = 0;
    virtual void draw() = 0;

    bool isActive() const;
    void setActive(bool active);
};
