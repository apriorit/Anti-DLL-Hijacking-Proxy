#include "pch.h"
#include "Proxy.h"
#include "DllLockGuard.h"

// Suppress specific warnings for this file: Don't use reinterpret_cast (type.1).
#pragma warning(disable: 26490)

// Suppress specific warnings for this file: Don't use a static_cast for arithmetic conversions. Use brace initialization, gsl::narrow_cast or gsl::narrow (type.1).
#pragma warning(disable: 26472)

// Suppress specific warnings for this file: Only index into arrays using constant expressions (bounds.2).
#pragma warning(disable: 26482)

// Suppress specific warnings for this file: Prefer to use gsl::at() instead of unchecked subscript operator (bounds.4).
#pragma warning(disable: 26446)

// Note: In a real-world scenario, the expected hash would be securely obtained or embedded.
static const std::wstring G_EXPECTED_DLL_SHA256_HASH = L"be4e3d1bc60a7187c7f0070ecc2654b5aae0bfa1678b186077386aea9229fcfc";

extern "C" IMAGE_DOS_HEADER __ImageBase;

std::optional<std::filesystem::path> Utils::GetModulePath()
{
	std::vector<wchar_t> path(MAX_PATH);

	if (!GetModuleFileNameW(reinterpret_cast<HMODULE>(&__ImageBase), path.data(), static_cast<DWORD>(path.size())))
	{
		return std::nullopt;
	}

	return std::filesystem::path(path.data()).parent_path();
}

std::vector<BYTE> Utils::ComputeFileHash(__in HANDLE targetHandle)
{
	if (targetHandle == INVALID_HANDLE_VALUE)
	{
		throw std::runtime_error("Invalid file handle");
	}
	
	BCRYPT_ALG_HANDLE hAlg = nullptr;
	NTSTATUS status = BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_SHA256_ALGORITHM, nullptr, 0);
	if (!NT_SUCCESS(status))
	{
		throw std::runtime_error("Failed to open SHA-256 algorithm provider");
	}

	DWORD hashLen = 0, resultLen = 0;
	status = BCryptGetProperty(hAlg, BCRYPT_HASH_LENGTH,
		reinterpret_cast<PUCHAR>(&hashLen), sizeof(DWORD), &resultLen, 0);
	if (!NT_SUCCESS(status))
	{
		BCryptCloseAlgorithmProvider(hAlg, 0);

		throw std::runtime_error("Failed to get hash length");
	}

	BCRYPT_HASH_HANDLE hHash = nullptr;
	std::vector<BYTE> hashObj(1024);
	status = BCryptCreateHash(hAlg, &hHash, hashObj.data(),
		static_cast<ULONG>(hashObj.size()), nullptr, 0, 0);
	if (!NT_SUCCESS(status)) 
	{
		BCryptCloseAlgorithmProvider(hAlg, 0);

		throw std::runtime_error("Failed to create hash object");
	}

	const LARGE_INTEGER distanceToMove{};
	if (!SetFilePointerEx(targetHandle, distanceToMove, nullptr, FILE_BEGIN))
	{
		throw std::runtime_error("Failed to set file pointer to beginning");
	}

	std::vector<BYTE> buffer(4096);

	DWORD bytesRead = 0;
	while (ReadFile(targetHandle, buffer.data(), static_cast<DWORD>(buffer.size()), &bytesRead, nullptr) && 
		bytesRead > 0)
	{
		status = BCryptHashData(hHash, buffer.data(), bytesRead, 0);
		if (!NT_SUCCESS(status))
		{
			BCryptDestroyHash(hHash);
			BCryptCloseAlgorithmProvider(hAlg, 0);

			throw std::runtime_error("Failed to hash data chunk");
		}
	}

	std::vector<BYTE> hash(hashLen);
	status = BCryptFinishHash(hHash, hash.data(), hashLen, 0);
	if (!NT_SUCCESS(status)) 
	{
		BCryptDestroyHash(hHash);
		BCryptCloseAlgorithmProvider(hAlg, 0);

		throw std::runtime_error("Failed to finalize hash");
	}

	BCryptDestroyHash(hHash);
	BCryptCloseAlgorithmProvider(hAlg, 0);

	return hash;
}

std::wstring Utils::ConvertHexToWstring(__in const std::vector<BYTE>& hash)
{
	std::wostringstream woss;
	woss << std::hex << std::setfill(L'0');

	for (const BYTE byte : hash) 
	{
		woss << std::setw(2) << static_cast<int>(byte);
	}

	return woss.str();
}

bool Utils::LoadSecureDll()
{
	if (g_realLibModule)
	{
		// Real Dll already loaded.
		return true; 
	}
	
	const auto dllDirectory = GetModulePath();
	if (!dllDirectory)
	{
		std::cerr << "[SecureLib] - Failed: Could not get module file name. Error: " << GetLastError() << std::endl;
		return false;
	}

	const auto realDllPath = dllDirectory.value() / L"SecureLib-real.dll";

	if (!std::filesystem::exists(realDllPath))
	{
		std::wcerr << L"[SecureLib] - Failed: " << realDllPath.c_str() << L" does not exist." << std::endl;
		return false;
	}

	try
	{
		// Lock the DLL file to prevent tampering and TOCTOU vulnerability during load.
		DllLockGuard dllLock(realDllPath.wstring());

		// TODO: There can be added more checks here.

		// Verify the DLL integrity using SHA-256 hash.
		const auto targetDllHash = ComputeFileHash(dllLock.get());
		if (ConvertHexToWstring(targetDllHash) != G_EXPECTED_DLL_SHA256_HASH)
		{
			// Do not load the DLL if verification fails.
			std::wcerr << "[SecureLib] - Failed: " << realDllPath.c_str() << " hash mismatch.The DLL may be tampered with." << std::endl;
			return false;
		}

		// Load the real Secure DLL.
		g_realLibModule = LoadLibraryExW(realDllPath.c_str(), nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR);
		if (!g_realLibModule)
		{
			std::wcerr << L"[SecureLib] - Failed: Could not load " << realDllPath.c_str() << ". Ensure it is in the same directory." << std::endl;
			return false;
		}
	}
	catch (const std::exception& ex)
	{
		std::cerr << "[SecureLib] - Exception: " << ex.what() << std::endl;
		return false;
	}

	realCheckLicense = reinterpret_cast<CheckLicenseFunc>(GetProcAddress(g_realLibModule, "CheckLicense"));;
	realEncryptInPlaceFile = reinterpret_cast<EncryptInPlaceFunc>(GetProcAddress(g_realLibModule, "SecureEncryptFileInPlace"));
	realDecryptInPlaceFile = reinterpret_cast<DecryptInPlaceFunc>(GetProcAddress(g_realLibModule, "SecureDecryptFileInPlace"));

	if (!realCheckLicense || !realEncryptInPlaceFile || !realDecryptInPlaceFile) 
	{
		FreeLibrary(g_realLibModule);
		g_realLibModule = nullptr;
		
		std::wcerr << "[SecureLib] - Failed: Unable to get function addresses from " << realDllPath.c_str() << std::endl;
		return false;
	}

	return true;
}

bool SecureEncryptFileInPlace(__in const std::wstring& filePath)
{
	std::cout << "[SecureLib] - Proxy SecureEncryptFileInPlace called.\n";

	if (!Utils::LoadSecureDll())
	{
		std::cerr << "[SecureLib] - Cannot proceed with SecureEncryptFileInPlace due to failed load/verify.\n";
		return false;
	}

	return realEncryptInPlaceFile(filePath);
}

bool SecureDecryptFileInPlace(__in const std::wstring& filePath)
{
	std::cout << "[SecureLib] - Proxy SecureDecryptFileInPlace called.\n";

	if (!Utils::LoadSecureDll())
	{
		std::cerr << "[SecureLib] - Cannot proceed with SecureDecryptFileInPlace due to failed load/verify.\n";
		return false;
	}

	return realDecryptInPlaceFile(filePath);
}

bool CheckLicense(__in const std::wstring& licenseKey) noexcept
{
	std::cout << "[SecureLib] - Proxy CheckLicense called.\n";

	if (!Utils::LoadSecureDll())
	{
		std::cerr << "[SecureLib] - Cannot proceed with CheckLicense due to failed load/verify.\n";
		return false;
	}

	return realCheckLicense(licenseKey);
}
