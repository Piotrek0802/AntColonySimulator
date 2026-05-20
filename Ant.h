#pragma once
#include "BaseObject.h"
#include <cmath>

class SimulationEngine;

/**
 * @brief Klasa bazowa dla wszystkich typow mrowek.
 *
 * Implementuje wspolne zachowania: ruch (steer), bladzenie (wander),
 * probkowanie feromonow (samplePheromoneDir), starzenie sie i smierc z glodu.
 */
class Ant : public BaseObject {
protected:
    float m_Speed;    ///< Maksymalna predkosc mrówki (px/s).
    float m_Health;   ///< Aktualne punkty zycia.
    float m_MaxHealth;///< Maksymalne punkty zycia.
    float m_Attack;   ///< Obrazenia zadawane w ataku.
    ColonyID m_ColonyID; ///< Identyfikator kolonii.

    sf::Vector2f m_velocity; ///< Aktualna predkosc wektora ruchu.
    sf::Vector2f m_target;   ///< Cel do ktorego drazy mrowka.
    float m_age;    ///< Aktualny wiek (sekundy symulacji).
    float m_maxAge; ///< Maksymalny wiek zanim mrowka umrze.

    // Mechanizm wykrywania zablokowania
    sf::Vector2f m_lastPos;   ///< Pozycja zapamietana do wykrycia zablokowania.
    float m_stuckTimer;       ///< Licznik czasu bez ruchu.
    float m_wanderTimer;      ///< Licznik czasu wymuszajacy zmiane celu.

    SimulationEngine* m_engine; ///< Wskaznik na silnik symulacji.

    /// @brief Steruje predkoscia i przesuwa mrówke w kierunku celu.
    void steer(float dt);

    /// @brief Wybiera nowy losowy cel (z uwzglednieniem granic mapy).
    void wander();

    /// @brief Probkuje siatkę feromonow i zwraca najlepszy kierunek.
    /// @param toFood true = szukaj jedzenia, false = wracaj do domu.
    sf::Vector2f samplePheromoneDir(bool toFood);

    /// @brief Zwraca odleglosc euklidesowa miedzy dwoma punktami.
    float distance(sf::Vector2f a, sf::Vector2f b) const;

public:
    /// @brief Konstruktor bazowy – inicjalizuje wspolne pola.
    Ant(ColonyID colonyID, SimulationEngine* engine);
    virtual ~Ant() = default;

    sf::FloatRect getBounds() const override;
    std::string getStatsString() const override;

    /// @brief Aktualizuje wiek i logike glodzenia. Wywoływana przez podklasy.
    void update(float dt) override;

    void setPosition(sf::Vector2f pos) override {
        m_position = pos;
        m_target   = pos;
        m_lastPos  = pos;
    }

    /// @brief Zmniejsza HP o podana wartosc.
    void takeDamage(float dmg) { m_Health -= dmg; }

    /// @brief Zwraca true jesli mrowka jest martwa (HP=0 lub zbyt stara).
    bool isDead() const { return m_Health <= 0 || m_age > m_maxAge; }

    /// @brief Zwraca identyfikator kolonii mrowki.
    ColonyID getColony() const { return m_ColonyID; }
};