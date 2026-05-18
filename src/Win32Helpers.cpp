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

#include "Win32Helpers.h"
#include <cstdio>
#include <stdexcept>
#include <vector>

std::wstring Win32Helpers::GetCurrentModuleFileName()
{
	// Get the handle to the currently executing module by passing the address
	// of this function to GetModuleHandleExW.
	// This should be more portable across compilers than the MSVC specific
	// __ImageBase linker variable.

	HMODULE dllModuleHandle = nullptr;

	if (!GetModuleHandleExW(
		GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
		reinterpret_cast<LPCWSTR>(GetCurrentModuleFileName),
		&dllModuleHandle))
	{
		throw std::runtime_error("GetCurrentModuleFileName: Failed to get the DLL module handle.");
	}

	// GetModuleFileNameW is not one of the Windows APIs that allow callers
	// to query the required buffer size, so it has to be called in a loop
	// until the buffer is big enough.

	constexpr size_t kModuleFileNameBufferChunkSize = 128;

	std::vector<wchar_t> moduleFileNameBuffer;
	size_t copied = 0;

	do
	{
		moduleFileNameBuffer.resize(moduleFileNameBuffer.size() + kModuleFileNameBufferChunkSize);

		copied = static_cast<size_t>(GetModuleFileNameW(
			dllModuleHandle,
			moduleFileNameBuffer.data(),
			static_cast<DWORD>(moduleFileNameBuffer.size())));
	} while (copied >= moduleFileNameBuffer.size());

	return std::wstring(moduleFileNameBuffer.data(), moduleFileNameBuffer.data() + copied);
}

void Win32Helpers::ThrowExceptionForWin32Error(const char* win32MethodName, DWORD error)
{
	char buffer[1024]{};

	std::snprintf(
		buffer,
		sizeof(buffer),
		"%s failed with error code %u.",
		win32MethodName,
		error);

	throw std::runtime_error(buffer);
}