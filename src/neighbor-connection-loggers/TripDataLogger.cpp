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

#include "TripDataLogger.h"
#include "cISC4RegionalCity.h"
#include "cISC4TrafficSource.h"
#include "cRZAutoRefCount.h"
#include "SC4List.h"
#include "SC4Rect.h"
#include <unordered_set>
#include <queue>

TripDataLogger::TripDataLogger(const std::filesystem::path& path)
	: NeighborConnectionLoggerBase(path)
{
}

void TripDataLogger::LogForCurrentCity()
{
	cISC4RegionalCity* currentRegionalCity = sc4App->GetRegionalCity();

	cRZBaseString name;

	currentRegionalCity->GetCityName(name);

	file.WriteLineFormatted("Trip data for %s:", name.ToChar());

	SC4List<cISC4NeighborConnection*> neighbors;

	currentRegionalCity->GetAllConnections(neighbors);

	for (const auto& pConnection : neighbors)
	{
		auto type = pConnection->GetType();

		if (type != cISC4NeighborsSimulator::ConnectionType::None
			&& type != cISC4NeighborsSimulator::ConnectionType::Pipe
			&& type != cISC4NeighborsSimulator::ConnectionType::PowerPole)
		{
			LogNeighborConnectionTripData(pConnection);
		}
	}
}

void TripDataLogger::LogForAllConnectedCities()
{
	cISC4RegionalCity* startingCity = sc4App->GetRegionalCity();

	std::unordered_set<cISC4RegionalCity*> visitedCities;
	std::queue<cRZAutoRefCount<cISC4RegionalCity>> citiesToVisit;

	visitedCities.emplace(startingCity);
	citiesToVisit.push(cRZAutoRefCount<cISC4RegionalCity>(startingCity, cRZAutoRefCount<cISC4RegionalCity>::kAddRef));

	while (!citiesToVisit.empty())
	{
		const cRZAutoRefCount<cISC4RegionalCity>& city = citiesToVisit.front();

		cRZBaseString name;

		city->GetCityName(name);

		file.WriteLineFormatted("Trip data for %s:", name.ToChar());

		SC4List<cISC4NeighborConnection*> connections;

		city->GetAllConnections(connections);

		for (const auto& pConnection : connections)
		{
			auto type = pConnection->GetType();

			if (type != cISC4NeighborsSimulator::ConnectionType::None
				&& type != cISC4NeighborsSimulator::ConnectionType::Pipe
				&& type != cISC4NeighborsSimulator::ConnectionType::PowerPole)
			{
				LogNeighborConnectionTripData(pConnection);

				cISC4RegionalCity* pOtherCity = pConnection->GetCityOnOtherSideOfConnection();

				if (pOtherCity)
				{
					// We exclude unestablished cities due to them appearing in the list as not having any neighbor connections.
					if (visitedCities.emplace(pOtherCity).second && pOtherCity->GetEstablished())
					{
						citiesToVisit.push(cRZAutoRefCount<cISC4RegionalCity>(pOtherCity, cRZAutoRefCount<cISC4RegionalCity>::kAddRef));
					}
				}
			}
		}

		citiesToVisit.pop();
	}
}

void TripDataLogger::LogNeighborConnectionTripData(cISC4NeighborConnection* pConnection)
{
	const char* const typeStr = GetConnectionTypeStr(pConnection->GetType());
	const cRZBaseString name = GetConnectedCityName(pConnection);

	int32_t connectionCellX = 0;
	int32_t connectionCellZ = 0;

	GetNeighborConnectionCell(pConnection, connectionCellX, connectionCellZ);

	file.WriteLineFormatted(
		"  %s connection to %s (cell x: %d, cell z: %d)",
		typeStr,
		name.ToChar(),
		connectionCellX,
		connectionCellZ);

	cISC4TrafficSource* pTrafficSource = pConnection->AsTrafficSource();

	if (pTrafficSource)
	{
		const SC4List<cSC4TripData>& tripData = *pTrafficSource->GetTripDataList();

		file.WriteLineFormatted("    %u TripData entries",	tripData.size());

		int entryIndex = 0;

		for (const auto& entry : tripData)
		{
			file.WriteLineFormatted("      entry %d", entryIndex++);
			LogTripDataStructure(entry);
		}
	}
}

void TripDataLogger::LogTripDataStructure(const cSC4TripData& data)
{
	LogTripDataVectorAsLine("        pathData1: ", data.pathData1);
	LogTripDataVectorAsLine("        pathData2: ", data.pathData2);
	file.WriteLineFormatted("        commuterCount: %u", data.commuterCount);
	file.WriteLineFormatted("        unknown4: 0x%02X", data.unknown4);
	file.WriteLineFormatted("        transitType: 0x%02X", data.transitType);
	file.WriteLineFormatted("        flags1: 0x%02X", data.flags1);
	file.WriteLineFormatted("        unknown5: 0x%02X", data.unknown5);
	file.WriteLineFormatted("        destinationTileX: %u", data.destinationTileX);
	file.WriteLineFormatted("        destinationTileZ: %u", data.destinationTileZ);
	file.WriteLineFormatted("        tripLength: %f", data.tripLength);
	file.WriteLineFormatted("        unknown6: 0x%02X", data.unknown6);
	file.WriteLineFormatted("        unknown7: 0x%02X", data.unknown7);
	file.WriteLineFormatted("        unknown8: 0x%02X", data.unknown8);
	file.WriteLineFormatted("        unknown9: 0x%02X", data.unknown9);
}

void TripDataLogger::LogTripDataVectorAsLine(const char* name, const SC4Vector<uint8_t>& vec)
{
	file.Write(name);

	const size_t size = vec.size();

	if (!vec.empty())
	{
		file.Write("{ ");

		for (const uint8_t& item : vec)
		{
			file.WriteFormatted("0x%02X ", item);
		}

		file.Write("}");
	}
	else
	{
		file.Write("empty");
	}

	file.Write("\n");
}
