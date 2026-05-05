#pragma once

#include "Ant.h"

class SoldierAnt : public Ant
{
private:
public:
	SoldierAnt(ColonyID _colonyID) : Ant(_colonyID) {};
	void draw(sf::RenderWindow& window) override;
	void update(float dt) override;
};

