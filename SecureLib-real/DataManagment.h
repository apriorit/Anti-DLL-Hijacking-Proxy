#pragma once

#ifdef SECURELIBREAL_EXPORTS
	#define SECURELIBREAL_API extern "C" __declspec(dllexport)
#else
	#define SECURELIBREAL_API extern "C" __declspec(dllimport)
#endif

// Encrypts the file at the specified path in place using XOR encryption.
SECURELIBREAL_API bool SecureEncryptFileInPlace(__in const std::wstring& filePath);

// Decrypts the file at the specified path in place using XOR encryption.
SECURELIBREAL_API bool SecureDecryptFileInPlace(__in const std::wstring& filePath);

// Validates the provided license key.
SECURELIBREAL_API bool CheckLicense(__in const std::wstring& licenseKey) noexcept;

