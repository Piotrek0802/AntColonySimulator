#pragma once
#include "BaseObject.h"

class SimulationEngine;
struct SimulationConfig;

/**
 * @brief Reprezentuje mrowisko jednej kolonii.
 *
 * Zarzadza populacja i grzybnia. Implementuje cykl Lotka-Volterra:
 * duza populacja zuzywa grzybnie → grzybnia spada → populacja maleje →
 * grzybnia odrasta → populacja rosnie.
 */
class Anthill : public BaseObject {
private:
  ColonyID m_colonyID; ///< Identyfikator kolonii mrowiska.
  int m_population;    ///< Aktualna liczba mrowek w populacji.

  float m_fungusHealth; ///< Zdrowie grzybni (0–100%).
  float m_fungusFood;   ///< Zapas jedzenia (lisci) w grzybni.
  float m_fungusWater;  ///< Zapas wody w grzybni.

  float m_spawnTimer; ///< Licznik czasu do narodzin kolejnej mrowki.
  float
      m_starvationTimer; ///< Licznik czasu do smierci kolejnej mrowki z glodu.

  SimulationEngine *m_engine; ///< Wskaznik na silnik symulacji.
  SimulationConfig m_cfg;     ///< Kopia konfiguracji (parametry balansu).

public:
  /// @brief Konstruktor – inicjalizuje mrowisko z podana konfiguracją.
  Anthill(ColonyID colonyID, sf::Vector2f pos, const SimulationConfig &cfg,
          SimulationEngine *engine);

  void draw(sf::RenderWindow &window) override;
  void update(float dt) override;
  sf::FloatRect getBounds() const override;
  std::string getStatsString() const override;

  ColonyID getColony() const { return m_colonyID; } ///< Zwraca ID kolonii.
  int getPopulation() const {
    return m_population;
  } ///< Zwraca aktualną populacje.
  float getFungusHealth() const {
    return m_fungusHealth;
  } ///< Zwraca zdrowie grzybni.
  float getFungusFood() const {
    return m_fungusFood;
  } ///< Zwraca zapas jedzenia.
  float getFungusWater() const { return m_fungusWater; } ///< Zwraca zapas wody.

  /// @brief Zwraca szybkosc utraty HP przez mrowki gdy grzybnia = 0.
  float getAntStarvationRate() const;

  /// @brief Dodaje zebrane zasoby do grzybni.
  void addResource(ResourceType type, float amount);

  /// @brief Zmniejsza populacje o 1 (wywolywane przy smierci mrowki).
  void decreasePopulation();

  /// @brief Zwieksza populacje o 1.
  void increasePopulation();

  /// @brief Zadaje obrazenia grzybni (np. atak zolnierza).
  void takeDamage(float dmg);

  /// @brief Aktualizuje konfiguracje (po resecie).
  void updateConfig(const SimulationConfig &cfg) { m_cfg = cfg; }
};