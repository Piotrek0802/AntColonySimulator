#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "BaseObject.h"
#include "Anthill.h"
#include "UIManager.h"
#include "ConfigManager.h"
#include "PheromoneGrid.h"

/**
 * @brief Glowny silnik symulacji – zarzadza petla gry, obiektami i logika.
 *
 * Odpowiada za: inicjalizacje swiata, aktualizacje obiektow,
 * obsluge wejscia uzytkownika i renderowanie klatek.
 */
class SimulationEngine {
private:
    sf::RenderWindow m_window;   ///< Okno SFML.
    UIManager        m_ui;       ///< Interfejs uzytkownika.
    ConfigManager    m_config;   ///< Konfiguracja ladowana z config.txt.
    sf::Clock        m_clock;    ///< Zegar do obliczania delta-time.
    SimStatus        m_status;   ///< Aktualny stan symulacji.

    float m_timeScale; ///< Mnoznik predkosci symulacji (1x / 2x / 10x).
    float m_spawnTimer;///< Licznik do spawnu zasobow.

    std::vector<BaseObject*> m_objects;  ///< Wszystkie obiekty na mapie (mrowki, zasoby, drapiezniki).
    std::vector<Anthill*>    m_anthills; ///< Mrowiska (oddzielnie dla szybkiego dostepu).
    PheromoneGrid m_pheromoneGrid;       ///< Siatka feromonow.

    /// @brief Obsluguje zdarzenia wejscia (zamkniecie okna, klikniecia, tekst).
    void handleInput();

    /// @brief Aktualizuje logike calej symulacji o scaledDt sekund.
    void update(float dt);

    /// @brief Rysuje mape i panele UI.
    void render();

    /// @brief Przetwarza akcje zwrocona przez UIManager.
    void processUIAction(UIAction action);

    /// @brief Tworzy poczatkowy swiat (mrowiska, zasoby, mrowki).
    void spawnInitialWorld();

    /// @brief Usuwa i zwalnia wszystkie obiekty ze swiata.
    void clearWorld();

public:
    /// @brief Konstruktor – laduje konfiguracje i tworzy poczatkowy swiat.
    SimulationEngine();

    /// @brief Destruktor – zwalnia pamiec wszystkich obiektow.
    ~SimulationEngine();

    /// @brief Uruchamia glowna petle gry (blokujaca).
    void start();

    /// @brief Zwraca referencje do siatki feromonow.
    PheromoneGrid& getPheromoneGrid() { return m_pheromoneGrid; }

    /// @brief Zwraca liste wszystkich obiektow na mapie.
    const std::vector<BaseObject*>& getObjects()  const { return m_objects; }

    /// @brief Zwraca liste mrowisk.
    const std::vector<Anthill*>&    getAnthills() const { return m_anthills; }

    /// @brief Zwraca wskaznik na mrowisko podanej kolonii (lub nullptr).
    Anthill* getAnthill(ColonyID col) const;

    /// @brief Zwraca aktualnie zaladowana konfiguracje.
    const SimulationConfig& getConfig() const { return m_config.getConfigRef(); }
};