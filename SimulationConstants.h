#pragma once

enum class SimStatus {
	Running,
	Paused,
	Stopped
};

enum class AntStatus {
	Searching,
	Returning,
	Wandering
};

enum class ShapeStatus {
	Circle,
	CircleEmp,
	Square,
	SquareEmp,
	Hexagon,
	HexagonEmp
};