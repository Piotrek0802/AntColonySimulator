#include "Ant.h"

Ant::Ant(ColonyID _colonyID) {
	m_ColonyID = _colonyID;
	m_shapeColor = ColonyColors.at(_colonyID);
}
