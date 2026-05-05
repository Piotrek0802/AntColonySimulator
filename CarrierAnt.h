#pragma once

#include "Ant.h"

class CarrierAnt : public Ant
{
private:
public:
	CarrierAnt(ColonyID _colonyID) : Ant(_colonyID) {};
	void draw(sf::RenderWindow& window) override;
	void update(float dt) override;
};

