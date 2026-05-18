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

#include "ConnectedCityLogger.h"
#include "cISC4RegionalCity.h"
#include "cRZAutoRefCount.h"
#include "SC4List.h"
#include <unordered_set>
#include <queue>

namespace
{
	CityConnectionTypes GetTypeFromNetworkConnection(cISC4NeighborsSimulator::ConnectionType type)
	{
		switch (type)
		{
		case cISC4NeighborsSimulator::ConnectionType::Rail:
			return CityConnectionTypes::Rail;
		case cISC4NeighborsSimulator::ConnectionType::Road:
			return CityConnectionTypes::Road;
		case cISC4NeighborsSimulator::ConnectionType::Highway:
			return CityConnectionTypes::Highway;
		case cISC4NeighborsSimulator::ConnectionType::PowerPole:
			return CityConnectionTypes::PowerPole;
		case cISC4NeighborsSimulator::ConnectionType::Pipe:
			return CityConnectionTypes::Pipe;
		case cISC4NeighborsSimulator::ConnectionType::Subway:
			return CityConnectionTypes::Subway;
		case cISC4NeighborsSimulator::ConnectionType::LightRail:
			return CityConnectionTypes::LightRail;
		case cISC4NeighborsSimulator::ConnectionType::Avenue:
			return CityConnectionTypes::Avenue;
		case cISC4NeighborsSimulator::ConnectionType::Ferry:
			return CityConnectionTypes::Ferry;
		case cISC4NeighborsSimulator::ConnectionType::DirtRoad:
			return CityConnectionTypes::DirtRoad;
		case cISC4NeighborsSimulator::ConnectionType::Monorail:
			return CityConnectionTypes::Monorail;
		case cISC4NeighborsSimulator::ConnectionType::GroundHighway:
			return CityConnectionTypes::GroundHighway;
		case cISC4NeighborsSimulator::ConnectionType::None:
		default:
			return CityConnectionTypes::None;
		}
	}
}

ConnectedCityLogger::ConnectedCityLogger(const std::filesystem::path& path, CityConnectionTypes types)
	: NeighborConnectionLoggerBase(path),
	  connectionTypes(types)
{
}

void ConnectedCityLogger::Execute()
{
	cISC4RegionalCity* startingCity = sc4App->GetRegionalCity();

	std::unordered_set<cISC4RegionalCity*> visitedCities;
	std::queue<cRZAutoRefCount<cISC4RegionalCity>> citiesToVisit;

	visitedCities.emplace(startingCity);
	citiesToVisit.push(cRZAutoRefCount<cISC4RegionalCity>(startingCity, cRZAutoRefCount<cISC4RegionalCity>::kAddRef));

	while (!citiesToVisit.empty())
	{
		const cRZAutoRefCount<cISC4RegionalCity>& city = citiesToVisit.front();

		file.WriteLineFormatted("%s:", GetRegionalCityName(city).ToChar());

		SC4List<cISC4NeighborConnection*> connections;

		city->GetAllConnections(connections);

		for (const auto& pConnection : connections)
		{
			const auto type = pConnection->GetType();

			if ((connectionTypes & GetTypeFromNetworkConnection(type)) != CityConnectionTypes::None)
			{
				cISC4RegionalCity* pOtherCity = pConnection->GetCityOnOtherSideOfConnection();

				if (pOtherCity)
				{
					file.WriteLineFormatted(
						"  %s connection to %s",
						GetConnectionTypeStr(type),
						GetRegionalCityName(pOtherCity).ToChar());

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