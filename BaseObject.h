#pragma once

#include <SFML/Graphics.hpp>

class BaseObject
{
private:
protected:
	double circleSize;
	sf::Color circleColor;
	sf::Vector2f position;
public:
	virtual ~BaseObject() = default;
	virtual void draw() = 0;
};

