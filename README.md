# sc4-neighbor-connection-logging

A DLL Plugin for SimCity 4 that adds a cheat code that logs various information about neighbor connections.

## Download

The plugin can be downloaded from the Releases tab: https://github.com/0xC0000054/sc4-neighbor-connection-logging/releases

## System Requirements

* SimCity 4 version 641
* Windows 10 or later
* [Microsoft Visual C++ 2022 x86 Redistribute](https://aka.ms/vs/17/release/vc_redist.x86.exe)

The plugin may work on Windows 7 or later, but I do not have the ability to test that.

## Installation

1. Close SimCity 4.
2. Copy _SC4NeighborConnectionLogging.dll_ into the top-level of the Plugins folder in the SimCity 4 installation directory or Documents/SimCity 4 directory.
3. Start SimCity 4.

## Usage

The DLL adds a _NeighborConnectionLogging_ cheat code with the following options.

`NeighborConnectionLogging ConnectedCities <connection type>` logs all cities that are reachable by the specified connection type.
The connection type values are shown in the following table.

| Connection Type | Description |
|-----------------|-------------|
| Power | An alias for PowerPole |
| Water | An alias for Pipe |
| Garbage | A combination of _Road_, _Highway_, _Avenue_, _DirtRoad_, and _GroundHighway_. |
| Road | |
| Rail | |
| Highway | |
| PowerPole | |
| Pipe | |
| Subway | |
| Avenue | |
| Ferry | |
| DirtRoad | |
| Monorail | |
| GroundHighway | |

`NeighborConnectionLogging EdgeDensity` logs the traffic simulator's edge density data for all connections in the city.

`NeighborConnectionLogging TripData [All]` logs the trip data for each neighbor connection.
The optional _All_ parameter will expand the logging to include all connected cities in the region. 

All options will write a log file in `Documents\SimCity 4\Logs`.

## Troubleshooting

The plugin should write a _SC4NeighborConnectionLogging.log_ file in the same folder as the plugin.    
The log contains status information for the most recent run of the plugin.

# License

This project is licensed under the terms of the GNU Lesser General Public License version 2.1 or (at your option) any later version published by the Free Software Foundation.    
See [LICENSE.txt](LICENSE.txt) for more information.

## 3rd party code

[gzcom-dll](https://github.com/nsgomez/gzcom-dll) - LGPL 2.1 or later License.      

# Source Code

## Prerequisites

* Visual Studio 2022
* `git submodule update --init --recursive`
* [VCPkg](https://github.com/microsoft/vcpkg) with the Visual Studio integration


## Building the plugin

* Open the solution in the `src` folder
* Update the post build events to copy the build output to you SimCity 4 application plugins folder.
* Build the solution

## Debugging the plugin

Visual Studio can be configured to launch SimCity 4 on the Debugging page of the project properties.
I configured the debugger to launch the game in a window with the following command line:    
`-intro:off -CPUcount:1 -w -CustomResolution:enabled -r1920x1080x32`

You may need to adjust the resolution for your screen.
