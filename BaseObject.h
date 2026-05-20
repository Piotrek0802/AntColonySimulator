#pragma once
#include <SFML/Graphics.hpp>
#include "SimulationConstants.h"
#include <string>

/**
 * @brief Klasa bazowa dla wszystkich obiektow symulacji (mrowki, zasoby, mrowiska).
 *
 * Definiuje wspolny interfejs: rysowanie, aktualizacja, granice i statystyki.
 */
class BaseObject {
protected:
    float m_shapeSize = 5.0f;               ///< Rozmiar ksztaltu (promien/polowa boku).
    sf::Color m_shapeColor = sf::Color::White; ///< Kolor ksztaltu.
    sf::Vector2f m_position = {0.f, 0.f};  ///< Pozycja srodka obiektu na mapie.

public:
    virtual ~BaseObject() = default;

    /// @brief Rysuje obiekt w oknie SFML.
    virtual void draw(sf::RenderWindow& window) = 0;

    /// @brief Aktualizuje stan obiektu o dt sekund.
    virtual void update(float dt) = 0;

    /// @brief Zwraca prostokat otaczajacy (do wykrywania klikniecia).
    virtual sf::FloatRect getBounds() const = 0;

    /// @brief Zwraca opis stanu obiektu (wyswietlany w panelu statystyk).
    virtual std::string getStatsString() const = 0;

    /// @brief Zwraca aktualna pozycje obiektu.
    sf::Vector2f getPosition() const { return m_position; }

    /// @brief Ustawia nowa pozycje obiektu.
    virtual void setPosition(sf::Vector2f pos) { m_position = pos; }
};