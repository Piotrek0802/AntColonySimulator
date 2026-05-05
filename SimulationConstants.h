#pragma once

#include <SFML/Graphics.hpp>
#include <map>

enum class SimStatus {
	Running,
	Paused,
	Stopped
};

enum class AntStatus {
	Searching,
	Returning,
	Wandering
};

enum class ShapeStatus {
	Circle,
	CircleEmp,
	Square,
	SquareEmp,
	Hexagon,
	HexagonEmp
};

enum class ColonyID {
	Blue,
	Red,
	Green
};

inline const std::map<ColonyID, sf::Color> ColonyColors = {
	{ ColonyID::Blue, sf::Color::Blue },
	{ ColonyID::Red, sf::Color::Red },
	{ ColonyID::Green, sf::Color::Green }
};