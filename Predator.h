#pragma once
#include "BaseObject.h"
#include <cmath>

/**
 * @brief Drapieznik bladzacy po mapie i atakujacy mrowki.
 *
 * Porusza sie losowo. Zolnierze moga go atakowac i zabic.
 * Nie nalezy do zadnej kolonii.
 */
class Predator : public BaseObject {
private:
    float m_speed;        ///< Predkosc poruszania (px/s).
    float m_health;       ///< Aktualne punkty zycia.
    sf::Vector2f m_target;///< Cel do ktorego drazy.

public:
    /// @brief Konstruktor – ustawia pozycje startowa.
    Predator(sf::Vector2f pos);

    void draw(sf::RenderWindow& window) override;
    void update(float dt) override;
    sf::FloatRect getBounds() const override;
    std::string getStatsString() const override;

    /// @brief Zmniejsza HP o podana wartosc.
    void takeDamage(float dmg) { m_health -= dmg; }

    /// @brief Zwraca true gdy drapieznik jest martwy.
    bool isDead() const { return m_health <= 0; }
};