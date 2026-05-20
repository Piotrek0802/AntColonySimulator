/// @file Resource.cpp
/// @brief Implementacja zasobu (liscie / woda) na mapie symulacji.
#include "Resource.h"

Resource::Resource(ResourceType type, sf::Vector2f pos, float amount)
    : m_type(type), m_amount(amount) {
    m_position  = pos;
    // Duze zasoby wyswietlaja sie wiekszym ksztaltem
    m_shapeSize = (amount > 100.0f) ? 20.0f : 8.0f;
    m_shapeColor = (m_type == ResourceType::Leaf)
        ? sf::Color(0, 200, 0)
        : sf::Color(0, 150, 255);
}

void Resource::draw(sf::RenderWindow& window) {
    if (m_type == ResourceType::Leaf) {
        // Liscie jako zielone kwadraty
        sf::RectangleShape shape({m_shapeSize * 2, m_shapeSize * 2});
        shape.setPosition(m_position);
        shape.setOrigin({m_shapeSize, m_shapeSize});
        shape.setFillColor(m_shapeColor);
        window.draw(shape);
    } else {
        // Woda jako niebieskie kola
        sf::CircleShape shape(m_shapeSize);
        shape.setPosition(m_position);
        shape.setOrigin({m_shapeSize, m_shapeSize});
        shape.setFillColor(m_shapeColor);
        window.draw(shape);
    }
}

void Resource::update(float /*dt*/) {
    // Zasob nie potrzebuje aktualizacji – zuzycie przez CarrierAnt::update()
}

sf::FloatRect Resource::getBounds() const {
    return sf::FloatRect(
        {m_position.x - m_shapeSize, m_position.y - m_shapeSize},
        {m_shapeSize * 2, m_shapeSize * 2});
}

std::string Resource::getStatsString() const {
    std::string typeStr = (m_type == ResourceType::Leaf) ? "Lisc" : "Woda";
    return "Zasob: " + typeStr + "\nIlosc: " + std::to_string((int)m_amount);
}