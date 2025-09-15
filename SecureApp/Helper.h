#pragma once

// Typedefs for function pointers to the DLL functions.
typedef bool (*CheckLicenseFunc)(const std::wstring&);
typedef bool (*EncryptInPlaceFunc)(const std::wstring&);
typedef bool (*DecryptInPlaceFunc)(const std::wstring&);

class Helper
{
public:
	// Reads the content of a file and returns it as a string.
	// If the file cannot be opened, it returns an empty string.
	static std::string GetFileContent(__in const std::wstring& _filePath);

	// Retrieves all command-line arguments and returns them as a vector of wide strings.
	// If the arguments are invalid or the count is not as expected, it returns an empty vector.
	static std::vector<std::wstring> RetrieverAllArguments(int argc, wchar_t** argv);
};

class SecurityLibraryHelper
{
public:
	explicit SecurityLibraryHelper(__in const bool& _useProxy = false) noexcept;

	// Loads the DLL and retrieves function pointers.
	// Returns true if successful, false otherwise.
	bool LoadSecureDll();

	// Wrapper methods to call the DLL functions.
	bool CallCheckLicense(__in const std::wstring& _licenseKey) const noexcept;
	bool CallEncryptInPlaceFile(__in const std::wstring& _path) const noexcept;
	bool CallDecryptInPlaceFile(__in const std::wstring& _path) const noexcept;

	~SecurityLibraryHelper();

	SecurityLibraryHelper(SecurityLibraryHelper&) = delete;
	SecurityLibraryHelper(SecurityLibraryHelper&&) = delete;
	SecurityLibraryHelper& operator=(const SecurityLibraryHelper&) = delete;
	SecurityLibraryHelper& operator=(SecurityLibraryHelper&&) = delete;

private:
	std::wstring m_dllPath;
	HMODULE m_hModule;

	CheckLicenseFunc m_pCheckLicense;
	EncryptInPlaceFunc m_pEncryptInPlaceFile;
	DecryptInPlaceFunc m_pDecryptInPlaceFile;
};
