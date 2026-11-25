#pragma once

#include <Windows.h>
#include <vector>
#include <string>
#include <fstream>
namespace external {
	struct CLibrary {
		HMODULE m_Module = NULL;
		const char* m_Name = nullptr;
		void GetFunction() {

		}
	};

	std::vector<CLibrary> m_LoadedLibs;

	void Load() {
		
		DWORD curDir = GetCurrentDirectory();
		
		HMODULE m = LoadLibrary(curDir);
		
	}
}