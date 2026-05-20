#pragma once
#include "Ant.h"

/**
 * @brief Mrowka-zwiadowca: eksploruje mape i zostawia sygnaly feromonowe o jedzeniu.
 *
 * Podklasa Ant. Podaza za sladami feromonow do jedzenia lub blodzy losowo.
 * Gdy znajdzie zasob, emituje silny sygnal "ToFood" i zawraca do bazy.
 */
class ScoutAnt : public Ant {
private:
    float m_pheromoneTimer; ///< Wewnetrzny licznik czasu (nieuzywany, zachowany dla rozszerzalnosci).

public:
    /// @brief Konstruktor – ustawia HP, predkosc i wiek z konfiguracji.
    ScoutAnt(ColonyID colonyID, SimulationEngine* engine, const SimulationConfig& cfg);

    /// @brief Rysuje zwiadowce jako trojkat wskazujacy kierunek.
    void draw(sf::RenderWindow& window) override;

    /// @brief Aktualizuje logike eksploracji i zostawiania feromonow.
    void update(float dt) override;
};