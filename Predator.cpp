#include "Predator.h"
#include <cstdlib>

Predator::Predator(sf::Vector2f pos) : m_speed(40.0f), m_health(200.0f) {
    m_position = pos;
    m_target = pos;
    m_shapeSize = 10.0f;
    m_shapeColor = sf::Color(100, 100, 100);
}

void Predator::draw(sf::RenderWindow& window) {
    sf::CircleShape shape(m_shapeSize, 5);
    shape.setPosition(m_position);
    shape.setOrigin({ m_shapeSize, m_shapeSize });
    shape.setFillColor(m_shapeColor);
    window.draw(shape);
}

void Predator::update(float dt) {
    float dist = std::sqrt((m_position.x - m_target.x) * (m_position.x - m_target.x) + (m_position.y - m_target.y) * (m_position.y - m_target.y));
    if (dist < 10.0f) {
        float angle = (rand() % 360) * 3.14159f / 180.0f;
        float r = 100.0f + (rand() % 200);
        m_target = m_position + sf::Vector2f(std::cos(angle) * r, std::sin(angle) * r);
    }
    
    sf::Vector2f dir = m_target - m_position;
    if (dist > 0) {
        dir.x /= dist;
        dir.y /= dist;
    }
    
    m_position += dir * m_speed * dt;
    
    if (m_position.x < 0) m_position.x = 0;
    if (m_position.y < 0) m_position.y = 0;
    if (m_position.x > 3200) m_position.x = 3200;
    if (m_position.y > 3200) m_position.y = 3200;
}

sf::FloatRect Predator::getBounds() const {
    return sf::FloatRect({ m_position.x - m_shapeSize, m_position.y - m_shapeSize }, { m_shapeSize * 2, m_shapeSize * 2 });
}

std::string Predator::getStatsString() const {
    return "Drapieznik\nHP: " + std::to_string((int)m_health);
}