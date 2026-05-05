#pragma once

#include <SFML/Graphics.hpp>
#include "SimulationConstants.h"

class BaseObject
{
private:
protected:
	float m_shapeSize=5;
	sf::Color m_shapeColor=sf::Color::White;
	sf::Vector2f m_position = { 0,0 };

	ShapeStatus m_shapeStatus;
public:
	virtual ~BaseObject() = default;
	virtual void draw(sf::RenderWindow& window) = 0;
	virtual void update(float dt) = 0;
};

