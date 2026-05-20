#include "Anthill.h"
#include "SimulationEngine.h"
#include "SimulationConstants.h"
#include <cstdint>
#include <string>
#include <cmath>

Anthill::Anthill(ColonyID colonyID, sf::Vector2f pos, const SimulationConfig& cfg, SimulationEngine* engine)
    : m_colonyID(colonyID), m_population(cfg.startPop), m_engine(engine), m_cfg(cfg),
      m_fungusHealth(100.0f), m_fungusFood(cfg.fungusStartFood), m_fungusWater(cfg.fungusStartWater),
      m_spawnTimer(0.0f), m_starvationTimer(0.0f) {
    m_position = pos;
    m_shapeSize = 30.0f;

    if (m_colonyID == ColonyID::Red)  m_shapeColor = sf::Color(180, 30, 30);
    else if (m_colonyID == ColonyID::Blue) m_shapeColor = sf::Color(30, 80, 200);
    else m_shapeColor = sf::Color(30, 160, 50);
}

void Anthill::draw(sf::RenderWindow& window) {
    // Zewnetrzny pierscien (tlo)
    sf::CircleShape ring(m_shapeSize + 4.0f);
    ring.setPosition(m_position);
    ring.setOrigin({ m_shapeSize + 4.0f, m_shapeSize + 4.0f });
    ring.setFillColor(sf::Color(0, 0, 0, 180));
    window.draw(ring);

    // Glowne cialo mrowiska
    sf::CircleShape shape(m_shapeSize);
    shape.setPosition(m_position);
    shape.setOrigin({ m_shapeSize, m_shapeSize });
    shape.setFillColor(m_shapeColor);
    window.draw(shape);

    // Wskaznik grzybni (bialy srodek, przezroczysty gdy slaba)
    float fungusRadius = 12.0f * (m_fungusHealth / 100.0f);
    if (fungusRadius > 1.0f) {
        sf::CircleShape fungus(fungusRadius);
        fungus.setPosition(m_position);
        fungus.setOrigin({ fungusRadius, fungusRadius });
        sf::Color fc(220, 220, 255, static_cast<std::uint8_t>(200.0f * (m_fungusHealth / 100.0f)));
        fungus.setFillColor(fc);
        window.draw(fungus);
    }

    // Pasek zdrowia grzybni nad mrowiskiem
    float barWidth = 60.0f;
    float barHeight = 6.0f;
    sf::Vector2f barPos = m_position + sf::Vector2f(-barWidth / 2.0f, -m_shapeSize - 14.0f);

    sf::RectangleShape barBg({ barWidth, barHeight });
    barBg.setPosition(barPos);
    barBg.setFillColor(sf::Color(60, 20, 20));
    window.draw(barBg);

    float healthFraction = m_fungusHealth / 100.0f;
    sf::RectangleShape barFg({ barWidth * healthFraction, barHeight });
    barFg.setPosition(barPos);
    sf::Color healthColor = (healthFraction > 0.5f)
        ? sf::Color(50, 200, 50)
        : (healthFraction > 0.2f ? sf::Color(220, 180, 0) : sf::Color(200, 40, 40));
    barFg.setFillColor(healthColor);
    window.draw(barFg);
}

void Anthill::update(float dt) {
    // --- Zuzycie grzybni przez populacje ---
    float consumption = static_cast<float>(m_population) * m_cfg.fungusConsumptionPerAnt * dt;
    m_fungusFood  -= consumption;
    m_fungusWater -= consumption;

    if (m_fungusFood  < 0.0f) m_fungusFood  = 0.0f;
    if (m_fungusWater < 0.0f) m_fungusWater = 0.0f;

    bool hasFood  = m_fungusFood  > 0.0f;
    bool hasWater = m_fungusWater > 0.0f;
    bool canLive  = hasFood && hasWater;

    // --- Regeneracja / degradacja grzybni ---
    if (canLive) {
        m_fungusHealth += m_cfg.fungusRegenRate * dt;
        if (m_fungusHealth > 100.0f) m_fungusHealth = 100.0f;
    } else {
        m_fungusHealth -= m_cfg.fungusStarvationRate * dt;
        if (m_fungusHealth < 0.0f) m_fungusHealth = 0.0f;
    }

    // --- Rozmnazanie (Lotka-Volterra: im lepsza grzybnia, tym szybciej) ---
    if (m_fungusHealth > 10.0f && m_population < m_cfg.maxPopulation) {
        // Szybkosc rozmnazania zalezy od zdrowia grzybni
        float spawnRate = m_cfg.spawnInterval / (m_fungusHealth / 100.0f);
        m_spawnTimer += dt;
        if (m_spawnTimer >= spawnRate) {
            m_population++;
            m_spawnTimer = 0.0f;
        }
    }

    // --- Wymieranie gdy grzybnia martwa ---
    if (m_fungusHealth <= 0.0f && m_population > m_cfg.minPopulation) {
        m_starvationTimer += dt;
        if (m_starvationTimer >= m_cfg.starvationInterval) {
            m_population--;
            m_starvationTimer = 0.0f;
        }
    } else {
        m_starvationTimer = 0.0f;
    }

    // Twarde granice populacji
    if (m_population < m_cfg.minPopulation) m_population = m_cfg.minPopulation;
    if (m_population > m_cfg.maxPopulation) m_population = m_cfg.maxPopulation;
}

sf::FloatRect Anthill::getBounds() const {
    return sf::FloatRect({ m_position.x - m_shapeSize, m_position.y - m_shapeSize },
                         { m_shapeSize * 2, m_shapeSize * 2 });
}

std::string Anthill::getStatsString() const {
    std::string col = (m_colonyID == ColonyID::Red) ? "Czerwona"
                    : (m_colonyID == ColonyID::Blue ? "Niebieska" : "Zielona");
    return "MROWISKO\nKolonia: " + col +
           "\nPopulacja: " + std::to_string(m_population) +
           "\n\nGRZYBNIA:\nZdrowie: " + std::to_string((int)m_fungusHealth) + "%" +
           "\nJedzenie: " + std::to_string((int)m_fungusFood) +
           "\nWoda: " + std::to_string((int)m_fungusWater);
}

float Anthill::getAntStarvationRate() const {
    return m_cfg.antStarvationRate;
}

void Anthill::addResource(ResourceType type, float amount) {
    if (type == ResourceType::Leaf)  m_fungusFood  += amount;
    else if (type == ResourceType::Water) m_fungusWater += amount;
}

void Anthill::decreasePopulation() {
    if (m_population > m_cfg.minPopulation) m_population--;
}

void Anthill::increasePopulation() {
    if (m_population < m_cfg.maxPopulation) m_population++;
}

void Anthill::takeDamage(float dmg) {
    m_fungusHealth -= dmg;
    if (m_fungusHealth < 0.0f) m_fungusHealth = 0.0f;
}
