/// @file ConfigManager.h
/// @brief Menedzer konfiguracji – laduje i zapisuje SimulationConfig z/do pliku tekstowego.
#pragma once
#include "SimulationConstants.h"
#include <string>

/**
 * @brief Laduje i zapisuje konfiguracje symulacji z/do pliku config.txt.
 *
 * Format pliku: klucz=wartosc, jeden parametr na linie.
 * Linie zaczynajace sie od '#' sa komentarzami i sa ignorowane.
 */
class ConfigManager {
private:
    SimulationConfig m_config; ///< Wewnetrzna kopia konfiguracji.
public:
    ConfigManager();

    /// @brief Laduje konfiguracje z pliku (ignoruje komentarze i biale znaki).
    void loadFromFile(const std::string& filename);

    /// @brief Zapisuje aktualna konfiguracje do pliku z komentarzami.
    void saveToFile(const std::string& filename) const;

    /// @brief Zwraca kopie aktualnej konfiguracji.
    SimulationConfig getConfig() const { return m_config; }

    /// @brief Zwraca stala referencje do konfiguracji (bez kopiowania).
    const SimulationConfig& getConfigRef() const { return m_config; }

    /// @brief Zastepuje aktualna konfiguracje podana wartoscia.
    void setConfig(const SimulationConfig& newConfig) { m_config = newConfig; }
};