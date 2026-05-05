#pragma once

#include "Ant.h"

class ScoutAnt : public Ant
{
private:
public:
	ScoutAnt(ColonyID _colonyID);
	void draw(sf::RenderWindow& window) override;
	void update(float dt) override;
};

