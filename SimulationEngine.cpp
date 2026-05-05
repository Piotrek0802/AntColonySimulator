#include "SimulationEngine.h"
#include <optional>

SimulationEngine::SimulationEngine() 
    : window(sf::VideoMode({ 1280, 720 }), "Ant Colony Simulator")
{
}

SimulationEngine::~SimulationEngine()
{
}

void SimulationEngine::start()
{
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        window.clear(sf::Color::Black);
        window.display();
    }
}