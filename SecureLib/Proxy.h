#pragma once

// Function pointer types for the SecureLib-real DLL functions.
typedef bool (*CheckLicenseFunc)(const std::wstring&);
typedef bool (*EncryptInPlaceFunc)(const std::wstring&);
typedef bool (*DecryptInPlaceFunc)(const std::wstring&);
static CheckLicenseFunc realCheckLicense = nullptr;
static EncryptInPlaceFunc realEncryptInPlaceFile = nullptr;
static DecryptInPlaceFunc realDecryptInPlaceFile = nullptr;

// Handle to the SecureLib-real DLL module.
static HMODULE g_realLibModule = nullptr;

static constexpr inline bool NT_SUCCESS(__in NTSTATUS status) noexcept
{
	return status >= 0;
}

namespace Utils
{
	// Retrieves the directory path of the current DLL.
	// Returns directory path on success, otherwise std::nullopt on failure.
	static std::optional<std::filesystem::path> GetModulePath();

	// Computes the SHA-256 hash of the file represented by the given handle.
	// Returns the hash as a vector of bytes.
	static std::vector<BYTE> ComputeFileHash(__in HANDLE targetHandle);

	// Converts a byte array (hash) to its hexadecimal wide string representation.
	// Returns the hex wide string.
	static std::wstring ConvertHexToWstring(__in const std::vector<BYTE>& hash);

	// Loads the SecureLib-real DLL and retrieves function pointers.
	// Returns true on success, false on failure.
	bool LoadSecureDll();
}

#ifdef SECURELIB_EXPORTS
	#define SECURELIB_API extern "C" __declspec(dllexport)
#else
	#define SECURELIB_API extern "C" __declspec(dllimport)
#endif

// Encrypts the file at the specified path in place using XOR encryption.
SECURELIB_API bool SecureEncryptFileInPlace(__in const std::wstring& filePath);

// Decrypts the file at the specified path in place using XOR encryption.
SECURELIB_API bool SecureDecryptFileInPlace(__in const std::wstring& filePath);

// Validates the provided license key.
SECURELIB_API bool CheckLicense(__in const std::wstring& licenseKey) noexcept;

