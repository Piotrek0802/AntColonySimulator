#include "Ant.h"
#include "Anthill.h"
#include "SimulationEngine.h"
#include <cstdlib>
#include <cmath>

/// Granice mapy – mrowki nie moga ich przekroczyc.
static const float MAP_MIN = 50.0f;
static const float MAP_MAX = 3950.0f;

Ant::Ant(ColonyID colonyID, SimulationEngine* engine)
    : m_ColonyID(colonyID), m_engine(engine), m_age(0.0f), m_Speed(50.0f),
    m_Health(100.0f), m_MaxHealth(100.0f), m_Attack(5.0f),
    m_stuckTimer(0.0f), m_wanderTimer(0.0f) {
    if (colonyID == ColonyID::Red)
        m_shapeColor = sf::Color::Red;
    else if (colonyID == ColonyID::Blue)
        m_shapeColor = sf::Color::Blue;
    else
        m_shapeColor = sf::Color::Green;

    m_maxAge = 600.0f + (rand() % 200);
    m_target = m_position;
    m_lastPos = m_position;
    m_velocity = { ((rand() % 100) / 100.0f) - 0.5f,
                  ((rand() % 100) / 100.0f) - 0.5f };
}

sf::FloatRect Ant::getBounds() const {
    return sf::FloatRect({ m_position.x - m_shapeSize, m_position.y - m_shapeSize },
        { m_shapeSize * 2, m_shapeSize * 2 });
}

std::string Ant::getStatsString() const {
    std::string col = (m_ColonyID == ColonyID::Red) ? "Czerwona"
        : (m_ColonyID == ColonyID::Blue ? "Niebieska" : "Zielona");
    return "Mrowka\nKolonia: " + col +
        "\nHP: " + std::to_string((int)m_Health) + "/" + std::to_string((int)m_MaxHealth) +
        "\nWiek: " + std::to_string((int)m_age) + "/" + std::to_string((int)m_maxAge);
}

float Ant::distance(sf::Vector2f a, sf::Vector2f b) const {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

/// @brief Klampuje pozycje do granic mapy z marginesem.
static sf::Vector2f clampToMap(sf::Vector2f pos) {
    if (pos.x < MAP_MIN) pos.x = MAP_MIN;
    if (pos.y < MAP_MIN) pos.y = MAP_MIN;
    if (pos.x > MAP_MAX) pos.x = MAP_MAX;
    if (pos.y > MAP_MAX) pos.y = MAP_MAX;
    return pos;
}

void Ant::wander() {
    if (distance(m_position, m_target) < 15.0f) {
        float angle = (rand() % 360) * 3.14159f / 180.0f;
        float r = 300.0f + (rand() % 500);

        if (Anthill* hill = m_engine->getAnthill(m_ColonyID)) {
            if (hill->getPopulation() > 100)
                r += 500.0f + (rand() % 1000);
        }

        // Cel ograniczony do granic mapy – zapobiega blokowaniu przy scianach
        sf::Vector2f newTarget = m_position +
            sf::Vector2f(std::cos(angle) * r, std::sin(angle) * r);
        m_target = clampToMap(newTarget);
    }
}

sf::Vector2f Ant::samplePheromoneDir(bool toFood) {
    float currentAngle = 0.0f;
    float speedSq = m_velocity.x * m_velocity.x + m_velocity.y * m_velocity.y;
    if (speedSq > 0.1f) {
        currentAngle = std::atan2(m_velocity.y, m_velocity.x);
    }
    else {
        currentAngle = (rand() % 360) * 3.14159f / 180.0f;
    }

    float angleL = currentAngle - 0.5f;
    float angleC = currentAngle;
    float angleR = currentAngle + 0.5f;

    float dist = 60.0f;
    sf::Vector2f posL = m_position + sf::Vector2f(std::cos(angleL) * dist, std::sin(angleL) * dist);
    sf::Vector2f posC = m_position + sf::Vector2f(std::cos(angleC) * dist, std::sin(angleC) * dist);
    sf::Vector2f posR = m_position + sf::Vector2f(std::cos(angleR) * dist, std::sin(angleR) * dist);

    // Klampujemy kierunki feromonow do granic mapy
    posL = clampToMap(posL);
    posC = clampToMap(posC);
    posR = clampToMap(posR);

    float valL = m_engine->getPheromoneGrid().sampleArea(posL, m_ColonyID, toFood, 30.0f);
    float valC = m_engine->getPheromoneGrid().sampleArea(posC, m_ColonyID, toFood, 30.0f);
    float valR = m_engine->getPheromoneGrid().sampleArea(posR, m_ColonyID, toFood, 30.0f);

    // Losowy szum zapobiega chodzeniu po identycznej sciezce
    valL += (rand() % 100) / 100.0f;
    valC += (rand() % 100) / 100.0f;
    valR += (rand() % 100) / 100.0f;

    if (valL > valC && valL > valR) return posL;
    if (valR > valC && valR > valL) return posR;
    return posC;
}

void Ant::steer(float dt) {
    sf::Vector2f desired = m_target - m_position;
    float dist = distance(m_position, m_target);

    if (dist > 0.0f) {
        desired.x /= dist;
        desired.y /= dist;
    }

    m_velocity.x += desired.x * dt * 150.0f;
    m_velocity.y += desired.y * dt * 150.0f;

    float speed = std::sqrt(m_velocity.x * m_velocity.x + m_velocity.y * m_velocity.y);
    if (speed > m_Speed) {
        m_velocity.x = (m_velocity.x / speed) * m_Speed;
        m_velocity.y = (m_velocity.y / speed) * m_Speed;
    }

    m_position += m_velocity * dt;

    // Odbicie od granic mapy – predkosc jest odwracana zamiast zerowania
    if (m_position.x < MAP_MIN) {
        m_position.x = MAP_MIN;
        m_velocity.x = std::abs(m_velocity.x); // odskakuj od lewej sciany
        m_target.x = m_position.x + 200.0f + (rand() % 500);
    }
    if (m_position.y < MAP_MIN) {
        m_position.y = MAP_MIN;
        m_velocity.y = std::abs(m_velocity.y); // odskakuj od gornej sciany
        m_target.y = m_position.y + 200.0f + (rand() % 500);
    }
    if (m_position.x > MAP_MAX) {
        m_position.x = MAP_MAX;
        m_velocity.x = -std::abs(m_velocity.x); // odskakuj od prawej sciany
        m_target.x = m_position.x - 200.0f - (rand() % 500);
    }
    if (m_position.y > MAP_MAX) {
        m_position.y = MAP_MAX;
        m_velocity.y = -std::abs(m_velocity.y); // odskakuj od dolnej sciany
        m_target.y = m_position.y - 200.0f - (rand() % 500);
    }
}

void Ant::update(float dt) {
    m_age += dt;
    if (m_age > m_maxAge) {
        m_Health = 0;
        return;
    }

    // Mrowka traci HP gdy grzybnia mrowiska jest martwa
    if (Anthill* hill = m_engine->getAnthill(m_ColonyID)) {
        if (hill->getFungusHealth() <= 0.0f)
            m_Health -= dt * hill->getAntStarvationRate();
    }

    // Detekcja zablokowania: jesli mrowka nie ruszyła sie przez 3 sekundy,
    // wymuś nowy losowy kierunek (unikanie krecenia w kolko)
    m_wanderTimer += dt;
    if (distance(m_position, m_lastPos) < 8.0f) {
        m_stuckTimer += dt;
        if (m_stuckTimer > 3.0f) {
            // Wymuś nowy kierunek – losowy kat, daleko od obecnej pozycji
            float angle = (rand() % 360) * 3.14159f / 180.0f;
            sf::Vector2f newTarget = m_position +
                sf::Vector2f(std::cos(angle) * 600.0f, std::sin(angle) * 600.0f);
            m_target = clampToMap(newTarget);
            m_velocity = { std::cos(angle) * m_Speed * 0.5f,
                           std::sin(angle) * m_Speed * 0.5f };
            m_stuckTimer = 0.0f;
        }
    }
    else {
        m_stuckTimer = 0.0f;
    }

    // Odswiezamy ostatnia zapamietana pozycje co 1 sekunde
    if (m_wanderTimer > 1.0f) {
        m_lastPos = m_position;
        m_wanderTimer = 0.0f;
    }
}