#pragma once

/// @brief Identyfikator kolonii mrowek.
enum class ColonyID {
    Red,   ///< Kolonia czerwona.
    Blue,  ///< Kolonia niebieska.
    Green  ///< Kolonia zielona.
};

/// @brief Typ zasobu na mapie.
enum class ResourceType {
    Leaf,  ///< Liscie – zrodlo jedzenia dla grzybni.
    Water  ///< Woda – zrodlo wody dla grzybni.
};

/// @brief Stan symulacji.
enum class SimStatus {
    Paused,  ///< Symulacja wstrzymana.
    Running  ///< Symulacja dziala.
};

/// @brief Akcje UI zwracane przez UIManager po kliknieciu.
enum class UIAction {
    None,          ///< Brak akcji.
    Start,         ///< Uruchom symulacje.
    Stop,          ///< Zatrzymaj symulacje.
    Speed1x,       ///< Ustaw predkosc x1.
    Speed2x,       ///< Ustaw predkosc x2.
    Speed10x,      ///< Ustaw predkosc x10.
    SetCustomSpeed,///< Ustaw predkosc z pola tekstowego.
    Results,       ///< Przelacz panel wynikow.
    Reset          ///< Zresetuj symulacje.
};

/**
 * @brief Struktura przechowujaca wszystkie parametry balansu rozgrywki.
 *
 * Ladowana z pliku config.txt przez ConfigManager.
 * Kazdy parametr jest opisany komentarzem.
 */
struct SimulationConfig {
    // --- Populacja ---
    int   startPop      = 20;  ///< Poczatkowa liczba mrowek w mrowiku.
    int   minPopulation = 5;   ///< Minimalna populacja (mrowisko nigdy nie zejdzie nizej).
    int   maxPopulation = 300; ///< Gorny limit populacji mrowika.

    // --- HP mrowek ---
    float hpScout   = 50.0f;  ///< Punkty zycia zwiadowcy.
    float hpSoldier = 150.0f; ///< Punkty zycia zolnierza.
    float hpCarrier = 100.0f; ///< Punkty zycia nosicza.

    // --- Szybkosci mrowek (px/s) ---
    float speedScout   = 80.0f; ///< Predkosc zwiadowcy.
    float speedSoldier = 60.0f; ///< Predkosc zolnierza.
    float speedCarrier = 50.0f; ///< Predkosc nosicza.

    // --- Balans walki ---
    float attackSoldier  = 15.0f; ///< Obrazenia zolnierza.
    float attackScout    = 5.0f;  ///< Obrazenia zwiadowcy.
    float attackCarrier  = 2.0f;  ///< Obrazenia nosicza.
    float attackCooldown = 1.0f;  ///< Przerwa miedzy atakami (sekundy).

    // --- Zasoby na mapie ---
    float resourceSpawnInterval = 1.0f;   ///< Co ile sekund proba spawnu zasobu.
    float resourceSpawnChance   = 0.10f;  ///< Szansa spawnu (0..1).
    float resourceSpreadChance  = 0.15f;  ///< Szansa rozrostu zasobu.
    int   resourceMaxCount      = 200;    ///< Maksymalna liczba zasobow naraz.
    float resourceStartAmount   = 150.0f; ///< Ilosc zasobu przy spawnie.
    float cargoValue            = 50.0f;  ///< Ile jedzenia niesie nosicz.

    // --- Grzybnia i cykl zycia (Lotka-Volterra) ---
    float fungusConsumptionPerAnt = 0.015f; ///< Zuzycie grzybni na mrowke/s.
    float fungusRegenRate         = 3.0f;   ///< Regen grzybni/s gdy jest jedzenie.
    float fungusStarvationRate    = 1.5f;   ///< Spadek grzybni/s bez jedzenia.
    float fungusStartFood         = 800.0f; ///< Poczatkowe jedzenie mrowiska.
    float fungusStartWater        = 800.0f; ///< Poczatkowa woda mrowiska.
    float spawnInterval           = 1.5f;   ///< Co ile s rodzi sie nowa mrowka.
    float starvationInterval      = 2.0f;   ///< Co ile s umiera mrowka z glodu.
    float antStarvationRate       = 0.3f;   ///< HP utrata/s gdy grzybnia = 0.

    // --- Wiek mrowek ---
    float antMinAge = 400.0f; ///< Minimalny wiek zycia mrowki.
    float antMaxAge = 800.0f; ///< Maksymalny wiek zycia mrowki.

    // --- Feromony ---
    float pheromoneDecayRate        = 0.995f; ///< Wspolczynnik zaniku feromonow.
    float scoutPheromoneStrength    = 5.0f;   ///< Sila feromonu zwiadowcy.
    float carrierPheromoneStrength  = 10.0f;  ///< Sila feromonu nosicza.
    float foodSignalStrength        = 300.0f; ///< Sila sygnalu znalezienia jedzenia.
};