#pragma once

#include <SFML/Graphics.hpp>
#include "SimulationConstants.h"

class BaseObject
{
private:
protected:
	float m_shapeSize;
	sf::Color m_shapeColor;
	sf::Vector2f m_position;

	ShapeStatus m_shapeStatus;
public:
	virtual ~BaseObject() = default;
	virtual void draw() = 0;
	virtual void update() = 0;
};

