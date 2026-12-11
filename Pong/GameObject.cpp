#include "GameObject.h"
#include "GameState.h"
#include <iostream>


int GameObject::m_next_id = 0;

GameObject::GameObject(GameState* state, const std::string& name)
    : m_state(state), m_name(name), m_id(m_next_id++), m_active(true) {
}

GameObject::~GameObject() {}

bool GameObject::isActive() const {
    return m_active;
}

void GameObject::setActive(bool active) {
    m_active = active;
}

