#include "ScoutAnt.h"

ScoutAnt::ScoutAnt(ColonyID _colonyID) : Ant(_colonyID) {}

void ScoutAnt::draw(sf::RenderWindow& window)
{
	sf::CircleShape shape(m_shapeSize);
	shape.setPosition(m_position);
	shape.setFillColor(m_shapeColor);

	window.draw(shape);
}
void ScoutAnt::update(float dt) {}