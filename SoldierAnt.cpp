#include "SoldierAnt.h"
#include "SimulationEngine.h"
#include "Predator.h"

SoldierAnt::SoldierAnt(ColonyID colonyID, SimulationEngine* engine, const SimulationConfig& cfg)
    : Ant(colonyID, engine), m_attackTimer(0.0f), m_cfg_attackCooldown(cfg.attackCooldown) {
    m_MaxHealth = cfg.hpSoldier;
    m_Health = m_MaxHealth;
    m_Attack = cfg.attackSoldier;
    m_Speed  = cfg.speedSoldier;
    m_shapeSize = 5.0f;
    m_maxAge = cfg.antMinAge + (rand() % (int)(cfg.antMaxAge - cfg.antMinAge + 1.0f));
}

void SoldierAnt::draw(sf::RenderWindow& window) {
    sf::RectangleShape shape({ m_shapeSize * 2, m_shapeSize * 2 });
    shape.setPosition(m_position);
    shape.setOrigin({ m_shapeSize, m_shapeSize });
    shape.setFillColor(m_shapeColor);
    shape.setOutlineColor(sf::Color(255, 255, 255, 160));
    shape.setOutlineThickness(1.5f);
    window.draw(shape);
}

void SoldierAnt::update(float dt) {
    Ant::update(dt);
    if (isDead()) return;

    m_attackTimer -= dt;

    BaseObject* targetEnemy   = nullptr;
    Anthill*    targetEnemyHill = nullptr;
    float minDist = 400.0f;

    // Szukaj wrogich mrowek i drapieznikow
    const auto& objects = m_engine->getObjects();
    for (size_t i = 0; i < objects.size(); ++i) {
        Ant* otherAnt = dynamic_cast<Ant*>(objects[i]);
        if (otherAnt && otherAnt->getColony() != m_ColonyID && !otherAnt->isDead()) {
            float d = distance(m_position, otherAnt->getPosition());
            if (d < minDist) { minDist = d; targetEnemy = otherAnt; }
        }
        Predator* pred = dynamic_cast<Predator*>(objects[i]);
        if (pred && !pred->isDead()) {
            float d = distance(m_position, pred->getPosition());
            if (d < minDist) { minDist = d; targetEnemy = pred; }
        }
    }

    // Szukaj wrogich mrowisk
    const auto& anthills = m_engine->getAnthills();
    for (size_t i = 0; i < anthills.size(); ++i) {
        if (anthills[i]->getColony() != m_ColonyID) {
            float d = distance(m_position, anthills[i]->getPosition());
            if (d < minDist) {
                minDist = d;
                targetEnemy = nullptr;
                targetEnemyHill = anthills[i];
            }
        }
    }

    if (targetEnemy) {
        m_target = targetEnemy->getPosition();
        if (minDist < 20.0f && m_attackTimer <= 0.0f) {
            Ant*     e = dynamic_cast<Ant*>(targetEnemy);
            Predator* p = dynamic_cast<Predator*>(targetEnemy);
            if (e) e->takeDamage(m_Attack);
            else if (p) p->takeDamage(m_Attack);
            m_attackTimer = m_cfg_attackCooldown;
        }
    } else if (targetEnemyHill) {
        m_target = targetEnemyHill->getPosition();
        if (minDist < 40.0f && m_attackTimer <= 0.0f) {
            targetEnemyHill->takeDamage(m_Attack);
            m_attackTimer = m_cfg_attackCooldown;
        }
    } else {
        wander();
    }

    steer(dt);
}