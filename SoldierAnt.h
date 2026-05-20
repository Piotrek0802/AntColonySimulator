#pragma once
#include "Ant.h"

/**
 * @brief Mrowka-zolnierz: atakuje wrogie mrowki, drapiezniki i mrowiska.
 *
 * Podklasa Ant. Szuka najblizszego wroga w zasiegu i atakuje go.
 * Gdy nie ma wrogich celów, blodzi po mapie.
 */
class SoldierAnt : public Ant {
private:
    float m_attackTimer;       ///< Czas pozostaly do nastepnego ataku.
    float m_cfg_attackCooldown;///< Przerwa miedzy atakami (z konfiguracji).

public:
    /// @brief Konstruktor – ustawia HP, obrazenia i predkosc z konfiguracji.
    SoldierAnt(ColonyID colonyID, SimulationEngine* engine, const SimulationConfig& cfg);

    /// @brief Rysuje zolnierza jako kwadrat z bialym obramowaniem.
    void draw(sf::RenderWindow& window) override;

    /// @brief Aktualizuje logike walki i bladzenia.
    void update(float dt) override;
};