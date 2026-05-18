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

#include "CityEdgeDensityLogger.h"
#include "cISC4RegionalCity.h"
#include "SC4List.h"

CityEdgeDensityLogger::CityEdgeDensityLogger(const std::filesystem::path& path)
	: NeighborConnectionLoggerBase(path),
	  pTrafficSim(sc4App->GetCity()->GetTrafficSimulator())
{
}

void CityEdgeDensityLogger::Execute()
{
	cISC4RegionalCity* currentRegionalCity = sc4App->GetRegionalCity();

	SC4List<cISC4NeighborConnection*> neighbors;

	currentRegionalCity->GetAllConnections(neighbors);

	for (const auto& pConnection : neighbors)
	{
		auto type = pConnection->GetType();

		if (type != cISC4NeighborsSimulator::ConnectionType::None
			&& type != cISC4NeighborsSimulator::ConnectionType::Pipe
			&& type != cISC4NeighborsSimulator::ConnectionType::PowerPole)
		{
			LogEdgeConnectionInfo(pConnection);
		}
	}
}

void CityEdgeDensityLogger::LogEdgeConnectionInfo(cISC4NeighborConnection* pConnection)
{
	const char* const typeStr = GetConnectionTypeStr(pConnection->GetType());
	const cRZBaseString name = GetConnectedCityName(pConnection);

	int32_t connectionCellX = 0;
	int32_t connectionCellZ = 0;

	GetNeighborConnectionCell(pConnection, connectionCellX, connectionCellZ);

	file.WriteLineFormatted(
		"%s connection to %s (cell x: %d, cell z: %d)",
		typeStr,
		name.ToChar(),
		connectionCellX,
		connectionCellZ);

	if (pTrafficSim)
	{
		file.WriteLine("  morning:");

		for (uint32_t i = 0; i < 10; i++)
		{
			const auto travelType = static_cast<cISC4TrafficSimulator::TravelType>(i);

			auto edgeDensity = pTrafficSim->GetTrafficEdgeDensity(
				connectionCellX,
				connectionCellZ,
				travelType,
				false);
			file.WriteLineFormatted("    Edge Density Matrix for travel type %u (total = %u):", i, edgeDensity->usage);
			LogEdgeDensityStructure(edgeDensity);
		}

		file.WriteLine("  evening:");

		for (uint32_t i = 0; i < 10; i++)
		{
			const auto travelType = static_cast<cISC4TrafficSimulator::TravelType>(i);

			auto edgeDensity = pTrafficSim->GetTrafficEdgeDensity(
				connectionCellX,
				connectionCellZ,
				travelType,
				false);
			file.WriteLineFormatted("    Edge Density Matrix for travel type %u (total = %u):", i, edgeDensity->usage);
			LogEdgeDensityStructure(edgeDensity);
		}
	}
}

void CityEdgeDensityLogger::LogEdgeDensityStructureInlineArrayAsLine(const char* name, const uint16_t* pData)
{
	file.WriteLineFormatted(
		"%s: { %hu, %hu, %hu, %hu }",
		name,
		pData[0],
		pData[1],
		pData[2],
		pData[3]);
}

void CityEdgeDensityLogger::LogEdgeDensityStructure(const cISC4TrafficSimulator::TrafficEdgeDensity* pData)
{
	LogEdgeDensityStructureInlineArrayAsLine("      unknown1", pData->unknown1);
	LogEdgeDensityStructureInlineArrayAsLine("      unknown2", pData->unknown2);
	LogEdgeDensityStructureInlineArrayAsLine("      unknown3", pData->unknown3);
	LogEdgeDensityStructureInlineArrayAsLine("      unknown4", pData->unknown4);
	file.WriteLineFormatted("      usage: %hu", pData->usage);
	LogEdgeDensityStructureInlineArrayAsLine("      unknown5", pData->unknown5);
	LogEdgeDensityStructureInlineArrayAsLine("      unknown6", pData->unknown6);
	LogEdgeDensityStructureInlineArrayAsLine("      unknown7", pData->unknown7);
	LogEdgeDensityStructureInlineArrayAsLine("      unknown8", pData->unknown8);
}

