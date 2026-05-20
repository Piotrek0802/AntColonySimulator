#pragma once
#include <vector>
#include <SFML/System/Vector2.hpp>
#include "SimulationConstants.h"

/**
 * @brief Siatka feromonow dla systemu ACO (Ant Colony Optimization).
 *
 * Dzieli mape na komorki (cells). Kazda komorka przechowuje poziom feromonu
 * "doJedzenia" i "doDomu" dla kazdej z 3 kolonii. Feromony zanikaja z czasem.
 */
class PheromoneGrid {
private:
    /// @brief Pojedyncza komorka siatki feromonow.
    struct Cell {
        float toFood[3] = {0.0f, 0.0f, 0.0f}; ///< Feromony "do jedzenia" (Red/Blue/Green).
        float toHome[3] = {0.0f, 0.0f, 0.0f}; ///< Feromony "do domu"     (Red/Blue/Green).
    };

    int   m_width;    ///< Szerokosc siatki w komorkach.
    int   m_height;   ///< Wysokosc siatki w komorkach.
    float m_cellSize; ///< Rozmiar jednej komorki (px).
    std::vector<Cell> m_grid; ///< Bufor wszystkich komorek.

    /// @brief Zwraca indeks komorki (z klampowaniem do granic).
    int getIndex(int x, int y) const {
        if (x < 0) x = 0; if (x >= m_width)  x = m_width  - 1;
        if (y < 0) y = 0; if (y >= m_height) y = m_height - 1;
        return y * m_width + x;
    }

    /// @brief Konwertuje ColonyID na indeks tablicy (0/1/2).
    int colToInt(ColonyID id) const {
        if (id == ColonyID::Red)  return 0;
        if (id == ColonyID::Blue) return 1;
        return 2;
    }

public:
    /// @brief Konstruktor – tworzy siatke o podanych wymiarach.
    PheromoneGrid(float width, float height, float cellSize);

    /// @brief Aplikuje ewaporacje feromonow (wywoływana co klatke).
    void update(float dt);

    /// @brief Dodaje feromony w danej pozycji.
    void addPheromone(sf::Vector2f pos, ColonyID col, bool isToFood, float amount);

    /// @brief Zwraca wartosc feromonu w pojedynczej komorce.
    float getPheromone(sf::Vector2f pos, ColonyID col, bool isToFood) const;

    /// @brief Zeruje cala siatke (uzywane przy resecie).
    void clearPheromones();

    /// @brief Sumuje feromony w obszarze o podanym promieniu (dla probkowania przez mrowki).
    float sampleArea(sf::Vector2f pos, ColonyID col, bool isToFood, float radius) const;
};
