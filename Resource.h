#pragma once

#include "BaseObject.h"

class Resource : public BaseObject
{
private:
public:
	void draw(sf::RenderWindow& window) override {}
	void update(float dt) override {}
};

