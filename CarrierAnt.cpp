#include "CarrierAnt.h"
#include "SimulationEngine.h"
#include "Resource.h"

CarrierAnt::CarrierAnt(ColonyID colonyID, SimulationEngine* engine, const SimulationConfig& cfg)
    : Ant(colonyID, engine), m_hasCargo(false),
    m_cfg_cargoValue(cfg.cargoValue), m_cfg_carrierPheromone(cfg.carrierPheromoneStrength) {
    m_MaxHealth = cfg.hpCarrier;
    m_Health = m_MaxHealth;
    m_Attack = cfg.attackCarrier;
    m_Speed = cfg.speedCarrier;
    m_shapeSize = 4.0f;
    m_maxAge = cfg.antMinAge + (rand() % (int)(cfg.antMaxAge - cfg.antMinAge + 1.0f));
}

void CarrierAnt::draw(sf::RenderWindow& window) {
    sf::RectangleShape shape({ m_shapeSize * 2, m_shapeSize * 2 });
    shape.setPosition(m_position);
    shape.setOrigin({ m_shapeSize, m_shapeSize });
    shape.setFillColor(m_shapeColor);
    if (m_hasCargo) {
        shape.setOutlineColor(m_cargoType == ResourceType::Leaf ? sf::Color(100, 255, 100) : sf::Color(100, 200, 255));
        shape.setOutlineThickness(2.0f);
    }
    window.draw(shape);
}

void CarrierAnt::update(float dt) {
    Ant::update(dt);
    if (isDead()) return;

    if (m_hasCargo) {
        // Niesie jedzenie – zostawia slad do jedzenia (zeby inne wiedzialy gdzie bylo)
        m_engine->getPheromoneGrid().addPheromone(
            m_position, m_ColonyID, true, m_cfg_carrierPheromone * dt);

        Anthill* hill = m_engine->getAnthill(m_ColonyID);
        if (hill) {
            if (distance(m_position, hill->getPosition()) < 35.0f) {
                hill->addResource(m_cargoType, m_cfg_cargoValue);
                m_hasCargo = false;
                // Odwroc sie po oddaniu jedzenia
                m_target = m_position + (m_position - hill->getPosition());
            }
            else {
                // Wracaj do domu po sladzie ToHome albo bezposrednio jesli blisko
                if (distance(m_position, hill->getPosition()) < 250.0f) {
                    m_target = hill->getPosition();
                }
                else if (distance(m_position, m_target) < 20.0f) {
                    sf::Vector2f phDir = samplePheromoneDir(false);
                    float signal = m_engine->getPheromoneGrid().sampleArea(phDir, m_ColonyID, false, 60.0f);
                    if (signal > 0.1f) {
                        m_target = phDir;
                    }
                    else {
                        m_target = hill->getPosition(); // Jesli zgubil slad domowy, wymus powrot do mrowiska
                    }
                }
            }
        }
    }
    else {
        // Szuka jedzenia – zostawia slad powrotny
        m_engine->getPheromoneGrid().addPheromone(
            m_position, m_ColonyID, false, m_cfg_carrierPheromone * dt);

        bool foundResource = false;
        Resource* bestRes = nullptr;
        float bestDist = 100.0f;
        Resource* fallbackRes = nullptr;
        float fallbackDist = 100.0f;

        Anthill* hill = m_engine->getAnthill(m_ColonyID);
        ResourceType preferredType = ResourceType::Leaf;
        if (hill && hill->getFungusWater() < hill->getFungusFood()) {
            preferredType = ResourceType::Water;
        }

        const auto& objects = m_engine->getObjects();
        for (size_t i = 0; i < objects.size(); ++i) {
            Resource* res = dynamic_cast<Resource*>(objects[i]);
            if (res && !res->isEmpty()) {
                float d = distance(m_position, res->getPosition());
                if (d < 100.0f) {
                    if (res->getType() == preferredType) {
                        if (d < bestDist) { bestDist = d; bestRes = res; }
                    }
                    else {
                        if (d < fallbackDist) { fallbackDist = d; fallbackRes = res; }
                    }
                }
            }
        }

        Resource* targetRes = bestRes ? bestRes : fallbackRes;

        if (targetRes) {
            m_target = targetRes->getPosition();
            foundResource = true;
            if (distance(m_position, targetRes->getPosition()) < 20.0f) {
                pickupCargo(targetRes->getType());
                targetRes->consume(m_cfg_cargoValue);
                // Odwroc sie po zebraniu jedzenia
                m_target = m_position + (m_position - targetRes->getPosition());
            }
        }

        if (!foundResource) {
            Anthill* currentHill = m_engine->getAnthill(m_ColonyID);
            // Ignoruj trop do jedzenia bedac zbyt blisko mrowiska (gdzie leza ogromne ilosci feromonow "Do jedzenia" porzucane przez wracajace mrowki)
            if (currentHill && distance(m_position, currentHill->getPosition()) < 150.0f) {
                if (distance(m_position, m_target) < 20.0f) {
                    wander();
                }
            }
            else if (distance(m_position, m_target) < 20.0f) {
                sf::Vector2f phDir = samplePheromoneDir(true);
                float signal = m_engine->getPheromoneGrid().sampleArea(phDir, m_ColonyID, true, 60.0f);
                if (signal > 0.1f) {
                    m_target = phDir;
                }
                else {
                    wander();
                }
            }
        }
    }

    steer(dt);
}

void CarrierAnt::pickupCargo(ResourceType type) {
    if (!m_hasCargo) {
        m_hasCargo = true;
        m_cargoType = type;
    }
}