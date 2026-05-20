// ConfigManager.cpp
#include "ConfigManager.h"
#include <fstream>
#include <sstream>
#include <string>

ConfigManager::ConfigManager() {}

// Pomocnicza funkcja: ucina biale znaki i komentarze
static std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

void ConfigManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        // Ignoruj komentarze i puste linie
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string key;
        if (!std::getline(iss, key, '=')) continue;
        key = trim(key);

        std::string valStr;
        if (!std::getline(iss, valStr)) continue;
        valStr = trim(valStr);
        // Ucinamy komentarz po wartosci
        size_t hashPos = valStr.find('#');
        if (hashPos != std::string::npos) valStr = trim(valStr.substr(0, hashPos));
        if (valStr.empty()) continue;

        float val = 0.0f;
        try { val = std::stof(valStr); } catch (...) { continue; }

        // --- Populacja ---
        if      (key == "startPop")      m_config.startPop      = static_cast<int>(val);
        else if (key == "minPopulation") m_config.minPopulation = static_cast<int>(val);
        else if (key == "maxPopulation") m_config.maxPopulation = static_cast<int>(val);
        // --- HP ---
        else if (key == "hpScout")   m_config.hpScout   = val;
        else if (key == "hpSoldier") m_config.hpSoldier = val;
        else if (key == "hpCarrier") m_config.hpCarrier = val;
        // --- Szybkosci ---
        else if (key == "speedScout")   m_config.speedScout   = val;
        else if (key == "speedSoldier") m_config.speedSoldier = val;
        else if (key == "speedCarrier") m_config.speedCarrier = val;
        // --- Balans walki ---
        else if (key == "attackSoldier")  m_config.attackSoldier  = val;
        else if (key == "attackScout")    m_config.attackScout    = val;
        else if (key == "attackCarrier")  m_config.attackCarrier  = val;
        else if (key == "attackCooldown") m_config.attackCooldown = val;
        // --- Zasoby ---
        else if (key == "resourceSpawnInterval") m_config.resourceSpawnInterval = val;
        else if (key == "resourceSpawnChance")   m_config.resourceSpawnChance   = val;
        else if (key == "resourceSpreadChance")  m_config.resourceSpreadChance  = val;
        else if (key == "resourceMaxCount")      m_config.resourceMaxCount      = static_cast<int>(val);
        else if (key == "resourceStartAmount")   m_config.resourceStartAmount   = val;
        else if (key == "cargoValue")            m_config.cargoValue            = val;
        // --- Grzybnia ---
        else if (key == "fungusConsumptionPerAnt") m_config.fungusConsumptionPerAnt = val;
        else if (key == "fungusRegenRate")         m_config.fungusRegenRate         = val;
        else if (key == "fungusStarvationRate")    m_config.fungusStarvationRate    = val;
        else if (key == "fungusStartFood")         m_config.fungusStartFood         = val;
        else if (key == "fungusStartWater")        m_config.fungusStartWater        = val;
        else if (key == "spawnInterval")           m_config.spawnInterval           = val;
        else if (key == "starvationInterval")      m_config.starvationInterval      = val;
        else if (key == "antStarvationRate")       m_config.antStarvationRate       = val;
        // --- Wiek mrowek ---
        else if (key == "antMinAge") m_config.antMinAge = val;
        else if (key == "antMaxAge") m_config.antMaxAge = val;
        // --- Feromony ---
        else if (key == "pheromoneDecayRate")       m_config.pheromoneDecayRate       = val;
        else if (key == "scoutPheromoneStrength")   m_config.scoutPheromoneStrength   = val;
        else if (key == "carrierPheromoneStrength") m_config.carrierPheromoneStrength = val;
        else if (key == "foodSignalStrength")       m_config.foodSignalStrength       = val;
    }
    file.close();
}

void ConfigManager::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    file << "# ===== KONFIGURACJA SYMULATORA MROWEK =====\n\n";

    file << "# --- Populacja ---\n";
    file << "startPop="      << m_config.startPop      << "\n";
    file << "minPopulation=" << m_config.minPopulation << "\n";
    file << "maxPopulation=" << m_config.maxPopulation << "\n\n";

    file << "# --- HP mrowek ---\n";
    file << "hpScout="   << m_config.hpScout   << "\n";
    file << "hpSoldier=" << m_config.hpSoldier << "\n";
    file << "hpCarrier=" << m_config.hpCarrier << "\n\n";

    file << "# --- Szybkosci mrowek ---\n";
    file << "speedScout="   << m_config.speedScout   << "\n";
    file << "speedSoldier=" << m_config.speedSoldier << "\n";
    file << "speedCarrier=" << m_config.speedCarrier << "\n\n";

    file << "# --- Balans walki ---\n";
    file << "attackSoldier="  << m_config.attackSoldier  << "\n";
    file << "attackScout="    << m_config.attackScout    << "\n";
    file << "attackCarrier="  << m_config.attackCarrier  << "\n";
    file << "attackCooldown=" << m_config.attackCooldown << "\n\n";

    file << "# --- Zasoby na mapie ---\n";
    file << "resourceSpawnInterval=" << m_config.resourceSpawnInterval << "\n";
    file << "resourceSpawnChance="   << m_config.resourceSpawnChance   << "\n";
    file << "resourceSpreadChance="  << m_config.resourceSpreadChance  << "\n";
    file << "resourceMaxCount="      << m_config.resourceMaxCount      << "\n";
    file << "resourceStartAmount="   << m_config.resourceStartAmount   << "\n";
    file << "cargoValue="            << m_config.cargoValue            << "\n\n";

    file << "# --- Grzybnia i cykl zycia (Lotka-Volterra) ---\n";
    file << "fungusConsumptionPerAnt=" << m_config.fungusConsumptionPerAnt << "\n";
    file << "fungusRegenRate="         << m_config.fungusRegenRate         << "\n";
    file << "fungusStarvationRate="    << m_config.fungusStarvationRate    << "\n";
    file << "fungusStartFood="         << m_config.fungusStartFood         << "\n";
    file << "fungusStartWater="        << m_config.fungusStartWater        << "\n";
    file << "spawnInterval="           << m_config.spawnInterval           << "\n";
    file << "starvationInterval="      << m_config.starvationInterval      << "\n";
    file << "antStarvationRate="       << m_config.antStarvationRate       << "\n\n";

    file << "# --- Wiek mrowek ---\n";
    file << "antMinAge=" << m_config.antMinAge << "\n";
    file << "antMaxAge=" << m_config.antMaxAge << "\n\n";

    file << "# --- Feromony ---\n";
    file << "pheromoneDecayRate="       << m_config.pheromoneDecayRate       << "\n";
    file << "scoutPheromoneStrength="   << m_config.scoutPheromoneStrength   << "\n";
    file << "carrierPheromoneStrength=" << m_config.carrierPheromoneStrength << "\n";
    file << "foodSignalStrength="       << m_config.foodSignalStrength       << "\n";

    file.close();
}
