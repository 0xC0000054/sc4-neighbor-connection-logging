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
#include "cSC4TripData.h"
#include "SC4Vector.h"

class TripDataLogger : NeighborConnectionLoggerBase
{
public:
	TripDataLogger(const std::filesystem::path& path);

	void LogForCurrentCity();

	void LogForAllConnectedCities();

private:
	void LogNeighborConnectionTripData(cISC4NeighborConnection* pConnection);

	void LogTripDataStructure(const cSC4TripData& data);

	void LogTripDataVectorAsLine(const char* name, const SC4Vector<uint8_t>& vec);
};