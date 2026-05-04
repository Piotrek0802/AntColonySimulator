#pragma once

#include "BaseObject.h"
#include "SimulationConstants.h"

class Ant : public BaseObject
{
protected:
	float m_Speed;
	float m_Health;
	float m_Attack;
	float m_DistanceView;
	bool m_CanCarry;
	bool m_IsCarrying;

	AntStatus m_Status;
public:
};

