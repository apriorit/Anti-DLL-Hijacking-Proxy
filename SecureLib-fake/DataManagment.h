#pragma once

#ifdef SECURELIBFAKE_EXPORTS
	#define SECURELIBFAKE_API extern "C" __declspec(dllexport)
#else
	#define SECURELIBFAKE_API extern "C" __declspec(dllimport)
#endif

// Encrypts the file at the specified path in place using XOR encryption.
SECURELIBFAKE_API bool SecureEncryptFileInPlace(__in const std::wstring& filePath);

// Decrypts the file at the specified path in place using XOR encryption.
SECURELIBFAKE_API bool SecureDecryptFileInPlace(__in const std::wstring& filePath);

// Validates the provided license key.
SECURELIBFAKE_API bool CheckLicense(__in const std::wstring& licenseKey) noexcept;

