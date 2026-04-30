#pragma once

#include "BaseObject.h"
#include "SimulationConstants.h"

class Ant : protected BaseObject
{
protected:
	double antSpeed;
	double antHealth;
	double antAttack;
	double antDistanceView;
	bool antCanCarry;
	bool antIsCarrying;

	AntState antStatus;
public:
};

