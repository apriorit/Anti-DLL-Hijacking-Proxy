#include "pch.h"

BOOL APIENTRY DllMain( HMODULE hModule,
					   DWORD  ul_reason_for_call,
					   LPVOID lpReserved
					 )
{
	UNREFERENCED_PARAMETER(hModule);
	UNREFERENCED_PARAMETER(lpReserved);
	
	switch (ul_reason_for_call)
	{
		case DLL_PROCESS_ATTACH:
			std::wcout << "\x1b[31m" << "[SecureLib-fake] - Malicious DLL loaded into process!" << "\x1b[0m" << std::endl;
			break;
		case DLL_THREAD_ATTACH:
		case DLL_THREAD_DETACH:
		case DLL_PROCESS_DETACH:
			break;
		default:
			break;
	}
	return TRUE;
}

