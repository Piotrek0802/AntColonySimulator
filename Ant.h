#pragma once

#include "BaseObject.h"
#include "SimulationConstants.h"

class Ant : public BaseObject
{
protected:
	float m_Speed=5;
	float m_Health=10;
	float m_Attack=2;
	float m_DistanceView=10;
	bool m_CanCarry=true;
	bool m_IsCarrying=false;

	AntStatus m_Status=AntStatus::Wandering;
	ColonyID m_ColonyID;
public:
	Ant(ColonyID _colonyID); 
};

