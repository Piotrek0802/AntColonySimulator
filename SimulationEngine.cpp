#include "SimulationEngine.h"
#include "ScoutAnt.h"
#include "SoldierAnt.h"
#include "CarrierAnt.h"
#include "Resource.h"
#include "Predator.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>

SimulationEngine::SimulationEngine()
    : m_window(sf::VideoMode({1600, 1000}), "Ant Simulator"),
      m_status(SimStatus::Paused),
      m_pheromoneGrid(4000.0f, 4000.0f, 20.0f),
      m_timeScale(1.0f),
      m_spawnTimer(0.0f) {
    srand(static_cast<unsigned>(time(nullptr)));
    m_window.setFramerateLimit(60);
    m_config.loadFromFile("config.txt");
    spawnInitialWorld();
}

SimulationEngine::~SimulationEngine() {
    clearWorld();
}

void SimulationEngine::clearWorld() {
    for (size_t i = 0; i < m_objects.size(); ++i)  delete m_objects[i];
    m_objects.clear();
    for (size_t i = 0; i < m_anthills.size(); ++i) delete m_anthills[i];
    m_anthills.clear();
    m_ui.resetGraphs();
}

void SimulationEngine::spawnInitialWorld() {
    clearWorld();
    m_config.loadFromFile("config.txt"); // Odczytaj na nowo przy resecie
    const SimulationConfig& cfg = m_config.getConfigRef();

    // Trzy mrowiska w rogach trojkata
    m_anthills.push_back(new Anthill(ColonyID::Red,   { 600.0f, 600.0f},   cfg, this));
    m_anthills.push_back(new Anthill(ColonyID::Blue,  {3400.0f, 600.0f},   cfg, this));
    m_anthills.push_back(new Anthill(ColonyID::Green, {2000.0f, 3200.0f},  cfg, this));

    // Poczatkowe zasoby wokol kazdego mrowiska
    for (size_t h = 0; h < m_anthills.size(); ++h) {
        sf::Vector2f center = m_anthills[h]->getPosition();
        for (int i = 0; i < 5; ++i) {
            float angle = (rand() % 360) * 3.14159f / 180.0f;
            float r     = 200.0f + (rand() % 400);
            sf::Vector2f pos = center + sf::Vector2f(std::cos(angle)*r, std::sin(angle)*r);
            m_objects.push_back(new Resource(ResourceType::Leaf,  pos, cfg.resourceStartAmount));
            pos = center + sf::Vector2f(std::cos(angle+0.5f)*r, std::sin(angle+0.5f)*r);
            m_objects.push_back(new Resource(ResourceType::Water, pos, cfg.resourceStartAmount));
        }
    }

    // Poczatkowe mrowki dla kazdego mrowiska
    for (size_t h = 0; h < m_anthills.size(); ++h) {
        Anthill* hill = m_anthills[h];
        for (int i = 0; i < hill->getPopulation(); ++i) {
            Ant* a = nullptr;
            int r = rand() % 100;
            if      (r < 30) a = new ScoutAnt   (hill->getColony(), this, cfg);
            else if (r < 80) a = new CarrierAnt  (hill->getColony(), this, cfg);
            else             a = new SoldierAnt  (hill->getColony(), this, cfg);

            a->setPosition(hill->getPosition() + sf::Vector2f(
                (float)(rand() % 60) - 30.0f,
                (float)(rand() % 60) - 30.0f));
            m_objects.push_back(a);
        }
    }

    m_pheromoneGrid.clearPheromones();
}

Anthill* SimulationEngine::getAnthill(ColonyID col) const {
    for (size_t i = 0; i < m_anthills.size(); ++i) {
        if (m_anthills[i]->getColony() == col) return m_anthills[i];
    }
    return nullptr;
}

void SimulationEngine::handleInput() {
    while (const std::optional<sf::Event> event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
        else if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            m_ui.handleResize(resized->size.x, resized->size.y);
        }
        else if (const auto* textEvt = event->getIf<sf::Event::TextEntered>()) {
            m_ui.handleTextEntered(textEvt->unicode);
        }
        else if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseBtn->button == sf::Mouse::Button::Left) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(m_window);
                UIAction action = m_ui.handleMouseClick(mousePos, m_window);
                processUIAction(action);

                // Zaznaczanie obiektow na mapie
                sf::Vector2f mapPos = m_window.mapPixelToCoords(mousePos, m_ui.getMapView());
                for (size_t i = 0; i < m_objects.size(); ++i) {
                    if (m_objects[i]->getBounds().contains(mapPos)) {
                        m_ui.setSelectedObject(m_objects[i]);
                        break;
                    }
                }
                for (size_t i = 0; i < m_anthills.size(); ++i) {
                    if (m_anthills[i]->getBounds().contains(mapPos)) {
                        m_ui.setSelectedObject(m_anthills[i]);
                        break;
                    }
                }
            }
        }
    }
}

void SimulationEngine::processUIAction(UIAction action) {
    switch (action) {
        case UIAction::Start:   m_status = SimStatus::Running; break;
        case UIAction::Stop:    m_status = SimStatus::Paused;  break;
        case UIAction::Speed1x: m_timeScale = 1.0f;  break;
        case UIAction::Speed2x: m_timeScale = 2.0f;  break;
        case UIAction::Speed10x:m_timeScale = 10.0f; break;
        case UIAction::SetCustomSpeed: {
            try { m_timeScale = std::stof(m_ui.getSpeedInputText()); } catch (...) {}
            break;
        }
        case UIAction::Reset:
            spawnInitialWorld();
            m_status = SimStatus::Paused;
            break;
        case UIAction::Results:
            m_ui.toggleResults();
            break;
        default: break;
    }
}

void SimulationEngine::update(float dt) {
    if (m_status == SimStatus::Paused) return;

    float scaledDt = dt * m_timeScale;
    const SimulationConfig& cfg = m_config.getConfigRef();

    // --- Spawn i rozrost zasobow ---
    m_spawnTimer += scaledDt;
    if (m_spawnTimer >= cfg.resourceSpawnInterval) {
        m_spawnTimer = 0.0f;

        // Losowy spawn nowych zasobow
        if ((rand() % 1000) < (int)(cfg.resourceSpawnChance * 1000.0f)) {
            m_objects.push_back(new Resource(ResourceType::Leaf,
                { (float)(rand() % 3800) + 100.0f, (float)(rand() % 3800) + 100.0f },
                cfg.resourceStartAmount));
            m_objects.push_back(new Resource(ResourceType::Water,
                { (float)(rand() % 3800) + 100.0f, (float)(rand() % 3800) + 100.0f },
                cfg.resourceStartAmount));
        }

        // Rozrost istniejacych zasobow
        int resCount = 0;
        for (size_t i = 0; i < m_objects.size(); ++i) {
            if (dynamic_cast<Resource*>(m_objects[i])) resCount++;
        }

        if (resCount < cfg.resourceMaxCount) {
            std::vector<BaseObject*> newResources;
            for (size_t i = 0; i < m_objects.size(); ++i) {
                Resource* r = dynamic_cast<Resource*>(m_objects[i]);
                if (!r) continue;
                if ((rand() % 1000) < (int)(cfg.resourceSpreadChance * 1000.0f)) {
                    float angle = (rand() % 360) * 3.14159f / 180.0f;
                    float dist  = 50.0f + (rand() % 100);
                    sf::Vector2f newPos = r->getPosition() + sf::Vector2f(std::cos(angle)*dist, std::sin(angle)*dist);
                    if (newPos.x > 50 && newPos.x < 3950 && newPos.y > 50 && newPos.y < 3950) {
                        newResources.push_back(new Resource(r->getType(), newPos, cfg.resourceStartAmount * 0.5f));
                    }
                }
                if (resCount + (int)newResources.size() >= cfg.resourceMaxCount) break;
            }
            for (size_t i = 0; i < newResources.size(); ++i) m_objects.push_back(newResources[i]);
        }
    }

    // --- Aktualizacja mrowisk ---
    for (size_t i = 0; i < m_anthills.size(); ++i) {
        m_anthills[i]->update(scaledDt);
    }

    // --- Aktualizacja feromnonow ---
    m_pheromoneGrid.update(scaledDt);

    // --- Aktualizacja obiektow (snapshot rozmiaru, bo moze rosnac przez spawny) ---
    size_t objCount = m_objects.size();
    for (size_t i = 0; i < objCount; ++i) {
        m_objects[i]->update(scaledDt);
    }

    // --- Urodziny nowych mrowek (tylko przez logike Anthill, tutaj BRAK spawnu) ---
    // Sprawdzamy ile jest mrowek kazdej kolonii i spawn nowych jesli mrowisko zdecydowalo
    // ze powinna byc ich wiecej (populacja w Anthill vs ilosc obiektow)
    for (size_t h = 0; h < m_anthills.size(); ++h) {
        Anthill* hill = m_anthills[h];
        int currentAnts = 0;
        for (size_t i = 0; i < m_objects.size(); ++i) {
            Ant* a = dynamic_cast<Ant*>(m_objects[i]);
            if (a && a->getColony() == hill->getColony()) currentAnts++;
        }

        // Spawnuj brakujace mrowki (Anthill zarzadza liczba m_population)
        // Ale nie spawnuj jesli populacja jest na minimum – to pozwala na naturalne wymieranie
        int desired = hill->getPopulation();
        int toSpawn = desired - currentAnts;
        // Ogranicz spawn na klatke zeby nie dostac lag spike
        if (toSpawn > 5) toSpawn = 5;

        for (int s = 0; s < toSpawn; ++s) {
            Ant* a = nullptr;
            int r = rand() % 100;
            if      (r < 30) a = new ScoutAnt   (hill->getColony(), this, cfg);
            else if (r < 80) a = new CarrierAnt  (hill->getColony(), this, cfg);
            else             a = new SoldierAnt  (hill->getColony(), this, cfg);

            a->setPosition(hill->getPosition() + sf::Vector2f(
                (float)(rand() % 60) - 30.0f,
                (float)(rand() % 60) - 30.0f));
            m_objects.push_back(a);
        }
    }

    // --- Usuwanie martwych/pustych obiektow ---
    for (size_t i = 0; i < m_objects.size(); ) {
        bool remove = false;
        Ant*     a    = dynamic_cast<Ant*>(m_objects[i]);
        Resource* res = dynamic_cast<Resource*>(m_objects[i]);
        Predator* pred = dynamic_cast<Predator*>(m_objects[i]);

        if      (a    && a->isDead())    remove = true;
        else if (res  && res->isEmpty()) remove = true;
        else if (pred && pred->isDead()) remove = true;

        if (remove) {
            if (m_ui.getSelectedObject() == m_objects[i]) m_ui.setSelectedObject(nullptr);
            // Gdy mrówka umiera, zmniejsz licznik w mrowiku
            if (a) {
                Anthill* hill = getAnthill(a->getColony());
                if (hill) hill->decreasePopulation();
            }
            delete m_objects[i];
            m_objects[i] = m_objects.back();
            m_objects.pop_back();
        } else {
            ++i;
        }
    }

    // --- Aktualizacja wykresow co sekunde ---
    m_ui.updateGraphs(m_anthills);
}

void SimulationEngine::render() {
    m_window.clear(sf::Color(15, 15, 25));

    // Rysowanie mapy
    m_window.setView(m_ui.getMapView());
    for (size_t i = 0; i < m_anthills.size(); ++i)  m_anthills[i]->draw(m_window);
    for (size_t i = 0; i < m_objects.size();  ++i)  m_objects[i]->draw(m_window);

    // Rysowanie paneli UI (statystyki, wykres, sterowanie)
    m_ui.draw(m_window, m_objects, m_anthills);

    m_window.display();
}

void SimulationEngine::start() {
    while (m_window.isOpen()) {
        float dt = m_clock.restart().asSeconds();
        if (dt > 0.1f) dt = 0.1f;
        handleInput();
        update(dt);
        render();
    }
}