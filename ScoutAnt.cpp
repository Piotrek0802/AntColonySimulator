#include "ScoutAnt.h"
#include "SimulationEngine.h"
#include "Resource.h"

ScoutAnt::ScoutAnt(ColonyID colonyID, SimulationEngine* engine, const SimulationConfig& cfg)
    : Ant(colonyID, engine), m_pheromoneTimer(0.0f) {
    m_MaxHealth = cfg.hpScout;
    m_Health = m_MaxHealth;
    m_Attack = cfg.attackScout;
    m_Speed = cfg.speedScout;
    m_shapeSize = 3.0f;
    m_maxAge = cfg.antMinAge + (rand() % (int)(cfg.antMaxAge - cfg.antMinAge + 1.0f));
}

void ScoutAnt::draw(sf::RenderWindow& window) {
    // Trojkat wskazujacy kierunek ruchu
    sf::CircleShape shape(m_shapeSize, 3);
    shape.setPosition(m_position);
    shape.setOrigin({ m_shapeSize, m_shapeSize });
    shape.setFillColor(m_shapeColor);
    window.draw(shape);
}

void ScoutAnt::update(float dt) {
    Ant::update(dt);
    if (isDead()) return;

    // Zwiadowca zawsze zostawia slad powrotny
    m_engine->getPheromoneGrid().addPheromone(
        m_position, m_ColonyID, false,
        m_engine->getConfig().scoutPheromoneStrength * dt);

    bool sawFood = false;
    const auto& objects = m_engine->getObjects();
    for (size_t i = 0; i < objects.size(); ++i) {
        Resource* res = dynamic_cast<Resource*>(objects[i]);
        if (res && !res->isEmpty() && distance(m_position, res->getPosition()) < 300.0f) {
            sawFood = true;
            // Rzuca silny sygnal jedzeniowy
            m_engine->getPheromoneGrid().addPheromone(
                m_position, m_ColonyID, true,
                m_engine->getConfig().foodSignalStrength);
            // Zmien cel na kierunek do domu (po sladzie)
            if (distance(m_position, m_target) < 100.0f) {
                m_target = samplePheromoneDir(false);
            }
            break;
        }
    }

    if (!sawFood) {
        Anthill* hill = m_engine->getAnthill(m_ColonyID);
        // Podobnie jak CarrierAnt, zwiadowca opuszczajacy baze na poczatku ignoruje feromony
        // zeby bezwladnie opuscic strefę "chmury" feromonow ToFood przed mrowiskiem.
        if (hill && distance(m_position, hill->getPosition()) < 150.0f) {
            if (distance(m_position, m_target) < 30.0f) {
                wander();
            }
        }
        else if (distance(m_position, m_target) < 30.0f) {
            sf::Vector2f phDir = samplePheromoneDir(true);
            // Sprawdz czy feromony daja jakikolwiek sygnal
            float signal = m_engine->getPheromoneGrid().sampleArea(phDir, m_ColonyID, true, 60.0f);
            if (signal > 0.1f) {
                m_target = phDir;
            }
            else {
                wander();
            }
        }
    }

    steer(dt);
}