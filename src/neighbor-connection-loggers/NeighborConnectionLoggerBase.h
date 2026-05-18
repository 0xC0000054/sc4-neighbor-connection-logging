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
#include "cISC4App.h"
#include "cISC4City.h"
#include "cISC4NeighborConnection.h"
#include "cISC4RegionalCity.h"
#include "cRZBaseString.h"
#include "Utf8TextOFStream.h"
#include "GZServPtrs.h"

class NeighborConnectionLoggerBase
{
protected:
	NeighborConnectionLoggerBase(const std::filesystem::path& path);

	static cRZBaseString GetConnectedCityName(const cISC4NeighborConnection* pConnection);
	static cRZBaseString GetRegionalCityName(const cISC4RegionalCity* pRegionalCity);
	static const char* GetConnectionTypeStr(cISC4NeighborsSimulator::ConnectionType type);

	void GetNeighborConnectionCell(
		const cISC4NeighborConnection* pConnection,
		int32_t& connectionCellX,
		int32_t& connectionCellZ) const;

	cISC4AppPtr sc4App;
	Utf8TextOFStream file;
};

