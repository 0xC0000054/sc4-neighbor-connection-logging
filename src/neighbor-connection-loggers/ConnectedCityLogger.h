/*
 * This file is part of sc4-neighbor-connection-logging, a DLL Plugin for SimCity 4
 * that adds a cheat code that logs various information about neighbor connections.
 *
 * Copyright (C) 2026 Nicholas Hayes
 *
 * sc4-neighbor-connection-logging is free software: you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation, either version 2.1 of
 * the License, or (at your option) any later version.
 *
 * sc4-neighbor-connection-logging is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with sc4-neighbor-connection-logging.
 * If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once
#include "NeighborConnectionLoggerBase.h"
#include <Windows.h>

enum class CityConnectionTypes : uint32_t
{
	None = 0,
	Road = 1 << 0,
	Rail = 1 << 1,
	Highway = 1 << 2,
	PowerPole = 1 << 3,
	Pipe = 1 << 4,
	Subway = 1 << 5,
	LightRail = 1 << 6,
	Avenue = 1 << 7,
	Ferry = 1 << 8,
	DirtRoad = 1 << 9,
	Monorail = 1 << 10,
	GroundHighway = 1 << 11,

	All = Road | Rail | Highway | PowerPole | Pipe | Subway | LightRail | Avenue | Ferry | DirtRoad | Monorail | GroundHighway
};

DEFINE_ENUM_FLAG_OPERATORS(CityConnectionTypes);

class ConnectedCityLogger : NeighborConnectionLoggerBase
{
public:
	ConnectedCityLogger(
		const std::filesystem::path& path,
		CityConnectionTypes connectionTypes);

	void Execute();

private:
	CityConnectionTypes connectionTypes;
};