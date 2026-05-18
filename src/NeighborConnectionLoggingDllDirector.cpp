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

#include "version.h"
#include "Logger.h"
#include "cIGZApp.h"
#include "cIGZCheatCodeManager.h"
#include "cIGZCOM.h"
#include "cIGZFrameWork.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZString.h"
#include "cISC4App.h"
#include "cISC4City.h"
#include "cISCLua.h"
#include "cRZMessage2COMDirector.h"
#include "cRZMessage2Standard.h"
#include "cRZBaseString.h"
#include "GZServPtrs.h"
#include "LogDirectoryManager.h"
#include "StringViewUtil.h"

#include "CityEdgeDensityLogger.h"
#include "ConnectedCityLogger.h"
#include "TripDataLogger.h"

#include <array>
#include <filesystem>
#include <fstream>
#include <memory>
#include <ranges>
#include <string>
#include <time.h>

using namespace std::string_view_literals;

static constexpr uint32_t kSC4MessagePostCityInit = 0x26D31EC1;
static constexpr uint32_t kSC4MessagePreCityShutdown = 0x26D31EC2;

static constexpr uint32_t kMessageCheatIssued = 0x230E27AC;

static constexpr uint32_t kNeighborConnectionLoggingDirectorID = 0xC114BA17;

static constexpr uint32_t kNeighborConnectionLoggingCheatID = 0xF8D4E57E;
static constexpr const char* kNeighborConnectionLoggingCheatName = "NeighborConnectionLogging";

static constexpr std::array<uint32_t, 2> RequiredNotifications =
{
	kSC4MessagePostCityInit,
	kSC4MessagePreCityShutdown,
};

namespace
{
	CityConnectionTypes GetConnectionTypeFromString(const std::string_view& type)
	{
		if (StringViewUtil::EqualsIgnoreCase(type, "Road"sv))
		{
			return CityConnectionTypes::Road;
		}
		else if (StringViewUtil::EqualsIgnoreCase(type, "Rail"sv))
		{
			return CityConnectionTypes::Rail;
		}
		else if (StringViewUtil::EqualsIgnoreCase(type, "Highway"sv))
		{
			return CityConnectionTypes::Highway;
		}
		else if (StringViewUtil::EqualsIgnoreCase(type, "PowerPole"sv))
		{
			return CityConnectionTypes::PowerPole;
		}
		else if (StringViewUtil::EqualsIgnoreCase(type, "Pipe"sv))
		{
			return CityConnectionTypes::Pipe;
		}
		else if (StringViewUtil::EqualsIgnoreCase(type, "Subway"sv))
		{
			return CityConnectionTypes::Subway;
		}
		else if (StringViewUtil::EqualsIgnoreCase(type, "LightRail"sv))
		{
			return CityConnectionTypes::LightRail;
		}
		else if (StringViewUtil::EqualsIgnoreCase(type, "Avenue"sv))
		{
			return CityConnectionTypes::Avenue;
		}
		else if (StringViewUtil::EqualsIgnoreCase(type, "Ferry"sv))
		{
			return CityConnectionTypes::Ferry;
		}
		else if (StringViewUtil::EqualsIgnoreCase(type, "DirtRoad"sv))
		{
			return CityConnectionTypes::DirtRoad;
		}
		else if (StringViewUtil::EqualsIgnoreCase(type, "Monorail"sv))
		{
			return CityConnectionTypes::Monorail;
		}
		else if (StringViewUtil::EqualsIgnoreCase(type, "GroundHighway"sv))
		{
			return CityConnectionTypes::GroundHighway;
		}

		return CityConnectionTypes::None;
	}
}

class NeighborConnectionLoggingDllDirector : public cRZMessage2COMDirector
{
public:
	NeighborConnectionLoggingDllDirector()
	{
		Logger& logger = Logger::GetInstance();
		logger.WriteLogFileHeader("SC4NeighborConnectionLogging v" PLUGIN_VERSION_STR);
	}

	uint32_t GetDirectorID() const
	{
		return kNeighborConnectionLoggingDirectorID;
	}

	void PostCityInit()
	{
		cISC4AppPtr sc4App;

		cIGZCheatCodeManager* pCCM = sc4App->GetCheatCodeManager();

		pCCM->RegisterCheatCode(kNeighborConnectionLoggingCheatID, cRZBaseString(kNeighborConnectionLoggingCheatName));
		pCCM->AddNotification2(this, 0);
	}

	void PreCityShutdown()
	{
		cISC4AppPtr sc4App;

		cIGZCheatCodeManager* pCCM = sc4App->GetCheatCodeManager();

		pCCM->UnregisterCheatCode(kNeighborConnectionLoggingCheatID);
		pCCM->RemoveNotification2(this, 0);
	}

	void ProcessCheatCode(cIGZMessage2Standard* pStandardMsg)
	{
		const uint32_t cheatID = static_cast<uint32_t>(pStandardMsg->GetData1());

		if (cheatID == kNeighborConnectionLoggingCheatID)
		{
			const cIGZString* cheatStr = static_cast<cIGZString*>(pStandardMsg->GetVoid2());

			std::vector<std::string_view> arguments;
			arguments.reserve(3);

			StringViewUtil::Split(
				std::string_view(cheatStr->ToChar(), cheatStr->Strlen()),
				' ',
				arguments);

			if (arguments.size() >= 2)
			{
				const std::string_view commandName = arguments[1];

				if (commandName == "EdgeDensity"sv)
				{
					CityEdgeDensityLogger logger(GetLogFilePath(commandName));

					logger.Execute();
				}
				else if (commandName == "TripData"sv)
				{
					TripDataLogger logger(GetLogFilePath(commandName));

					if (arguments.size() == 3 && StringViewUtil::EqualsIgnoreCase(arguments[2], "All"sv))
					{
						logger.LogForAllConnectedCities();
					}
					else
					{
						logger.LogForCurrentCity();
					}
				}
				else if (commandName == "ConnectedCities"sv)
				{
					CityConnectionTypes connectionTypes = CityConnectionTypes::None;

					if (arguments.size() >= 3)
					{
						if (arguments.size() == 3)
						{
							const std::string_view type = arguments[2];

							if (StringViewUtil::EqualsIgnoreCase(type, "All"sv))
							{
								connectionTypes = CityConnectionTypes::All;
							}
							else if (StringViewUtil::EqualsIgnoreCase(type, "Garbage"sv))
							{
								connectionTypes = CityConnectionTypes::Road
									| CityConnectionTypes::Highway
									| CityConnectionTypes::Avenue
									| CityConnectionTypes::DirtRoad
									| CityConnectionTypes::GroundHighway;
							}
							else if (StringViewUtil::EqualsIgnoreCase(type, "Power"sv))
							{
								connectionTypes = CityConnectionTypes::PowerPole;
							}
							else if (StringViewUtil::EqualsIgnoreCase(type, "Water"sv))
							{
								connectionTypes = CityConnectionTypes::Pipe;
							}
							else
							{
								connectionTypes = GetConnectionTypeFromString(type);
							}
						}
						else
						{
							for (const auto& item : std::ranges::drop_view(arguments, 2))
							{
								connectionTypes |= GetConnectionTypeFromString(item);
							}
						}
					}
					else
					{
						connectionTypes = CityConnectionTypes::All;
					}

					if (connectionTypes != CityConnectionTypes::None)
					{
						ConnectedCityLogger logger(GetLogFilePath(commandName), connectionTypes);

						logger.Execute();
					}
				}
			}
		}
	}

	std::filesystem::path GetLogFilePath(const std::string_view& commandName)
	{
		// Build a file name in the format: NeighborConnectionLogging <Command Name> YYYY-mm-dd.log

		std::string fileName = kNeighborConnectionLoggingCheatName;
		fileName.append(1, ' ');
		fileName.append(commandName);
		fileName.append(1, ' ');

		time_t rawTime;

		time(&rawTime);
		tm timeInfo{};

		localtime_s(&timeInfo, &rawTime);

		constexpr size_t timeBufferSize = 80;

		char timeBuffer[timeBufferSize]{};

		size_t length = strftime(timeBuffer, timeBufferSize, "%Y%m%dT%H%M%S.log", &timeInfo);

		fileName.append(timeBuffer, length);

		return logDirectoryManager.GetLogFilePath(fileName);
	}

	bool DoMessage(cIGZMessage2* pMessage)
	{
		switch (pMessage->GetType())
		{
		case kSC4MessagePostCityInit:
			PostCityInit();
			break;
		case kSC4MessagePreCityShutdown:
			PreCityShutdown();
			break;
		case kMessageCheatIssued:
			ProcessCheatCode(reinterpret_cast<cIGZMessage2Standard*>(pMessage));
			break;
		}

		return true;
	}

	bool OnStart(cIGZCOM * pCOM)
	{
		mpFrameWork->AddHook(this);
		return true;
	}

	bool PostAppInit()
	{
		cIGZMessageServer2Ptr ms2;

		for (uint32_t messageID : RequiredNotifications)
		{
			ms2->AddNotification(this, messageID);
		}

		return true;
	}

	LogDirectoryManager logDirectoryManager;
};

cRZCOMDllDirector* RZGetCOMDllDirector() {
	static NeighborConnectionLoggingDllDirector sDirector;
	return &sDirector;
}