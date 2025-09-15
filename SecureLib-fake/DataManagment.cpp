#include "pch.h"
#include "DataManagment.h"

bool SecureEncryptFileInPlace(__in const std::wstring& filePath)
{
	UNREFERENCED_PARAMETER(filePath);
	
	std::wcout << "\x1b[31m" << "[SecureLib-fake] - SecureEncryptFileInPlace: ALWAYS returning true. The function call bypassed!" << "\x1b[0m" << std::endl;

	return true;
}

bool SecureDecryptFileInPlace(__in const std::wstring& filePath)
{
	UNREFERENCED_PARAMETER(filePath);

	std::wcout << "\x1b[31m" << "[SecureLib-fake] - SecureDecryptFileInPlace: ALWAYS returning true. The function call bypassed!" << "\x1b[0m" << std::endl;

	return true;
}

bool CheckLicense(__in const std::wstring& licenseKey) noexcept
{
	std::wcout << "\x1b[31m" << "[SecureLib-fake] - CheckLicense: ALWAYS returning VALID for key \""
		<< licenseKey << "\". License bypassed!" << "\x1b[0m" << std::endl;

	return true;
}
