#pragma once

#include <SFML/Graphics.hpp>

class SimulationEngine
{
private:
	sf::RenderWindow window;
public:
	SimulationEngine();
	~SimulationEngine();
	void start();
};

