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

#include "NeighborConnectionLoggerBase.h"
#include <stdarg.h>

NeighborConnectionLoggerBase::NeighborConnectionLoggerBase(const std::filesystem::path& path)
	: file(path)
{
}

cRZBaseString NeighborConnectionLoggerBase::GetConnectedCityName(const cISC4NeighborConnection* pConnection)
{
	return GetRegionalCityName(pConnection->GetCityOnOtherSideOfConnection());
}

cRZBaseString NeighborConnectionLoggerBase::GetRegionalCityName(const cISC4RegionalCity* pRegionalCity)
{
	cRZBaseString name;

	if (pRegionalCity)
	{
		pRegionalCity->GetCityName(name);
	}

	return name;
}

const char* NeighborConnectionLoggerBase::GetConnectionTypeStr(cISC4NeighborsSimulator::ConnectionType type)
{
	const char* typeStr = "Unknown";

	switch (type)
	{
	case cISC4NeighborsSimulator::ConnectionType::None:
		typeStr = "None";
		break;
	case cISC4NeighborsSimulator::ConnectionType::Rail:
		typeStr = "Rail";
		break;
	case cISC4NeighborsSimulator::ConnectionType::Road:
		typeStr = "Road";
		break;
	case cISC4NeighborsSimulator::ConnectionType::Highway:
		typeStr = "Highway";
		break;
	case cISC4NeighborsSimulator::ConnectionType::PowerPole:
		typeStr = "PowerPole";
		break;
	case cISC4NeighborsSimulator::ConnectionType::Pipe:
		typeStr = "Pipe";
		break;
	case cISC4NeighborsSimulator::ConnectionType::Subway:
		typeStr = "Subway";
		break;
	case cISC4NeighborsSimulator::ConnectionType::LightRail:
		typeStr = "LightRail";
		break;
	case cISC4NeighborsSimulator::ConnectionType::Avenue:
		typeStr = "Avenue";
		break;
	case cISC4NeighborsSimulator::ConnectionType::Ferry:
		typeStr = "Ferry";
		break;
	case cISC4NeighborsSimulator::ConnectionType::DirtRoad:
		typeStr = "DirtRoad";
		break;
	case cISC4NeighborsSimulator::ConnectionType::Monorail:
		typeStr = "Monorail";
		break;
	case cISC4NeighborsSimulator::ConnectionType::GroundHighway:
		typeStr = "GroundHighway";
		break;
	}

	return typeStr;
}

void NeighborConnectionLoggerBase::GetNeighborConnectionCell(
	const cISC4NeighborConnection* pConnection,
	int32_t& connectionCellX,
	int32_t& connectionCellZ) const
{
	pConnection->GetConnectionCell(connectionCellX, connectionCellZ);

	cISC4City* pCity = sc4App->GetCity();

	const uint32_t cellCountX = pCity->CellCountX();
	const uint32_t cellCountZ = pCity->CellCountZ();

	if (connectionCellX == -1)
	{
		// western neighbor
		connectionCellX = 0;
	}
	else if (static_cast<uint32_t>(connectionCellX) == cellCountX)
	{
		// eastern neighbor
		connectionCellX = static_cast<int32_t>(cellCountX - 1);
	}

	if (connectionCellZ == -1)
	{
		// northern neighbor
		connectionCellZ = 0;
	}
	else if (static_cast<uint32_t>(connectionCellZ) == cellCountZ)
	{
		// southern neighbor
		connectionCellZ = static_cast<int32_t>(cellCountZ - 1);
	}
}
