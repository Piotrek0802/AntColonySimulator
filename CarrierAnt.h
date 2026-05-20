#pragma once
#include "Ant.h"

/**
 * @brief Mrowka-nosicz: zbiera zasoby z mapy i zanosi je do mrowiska.
 *
 * Podklasa Ant. W trybie "pusty" podaza za sladami ToFood.
 * Po zabraniu zasobu (m_hasCargo=true) wraca do mrowiska po sladach ToHome.
 */
class CarrierAnt : public Ant {
private:
    bool         m_hasCargo;           ///< Czy mrowka aktualnie niesie zasob.
    ResourceType m_cargoType;          ///< Typ niesionego zasobu (Leaf/Water).
    float        m_cfg_cargoValue;     ///< Ile zasobu niesie (z konfiguracji).
    float        m_cfg_carrierPheromone; ///< Sila zostawianego feromonu (z konfiguracji).

public:
    /// @brief Konstruktor – ustawia parametry z konfiguracji.
    CarrierAnt(ColonyID colonyID, SimulationEngine* engine, const SimulationConfig& cfg);

    /// @brief Rysuje nosicza jako kwadrat (z obramowaniem gdy niesie zasob).
    void draw(sf::RenderWindow& window) override;

    /// @brief Aktualizuje logike zbierania i przynoszenia zasobow.
    void update(float dt) override;

    /// @brief Zapisuje typ ladowni (wywolywane przy podniesieniu zasobu).
    void pickupCargo(ResourceType type);
};