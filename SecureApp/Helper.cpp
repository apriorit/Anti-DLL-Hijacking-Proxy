#include "pch.h"
#include "Helper.h"

// Suppress specific warnings for this file: Prefer to use gsl::at() instead of unchecked subscript operator (bounds.4).
#pragma warning(disable: 26446)

// Suppress specific warnings for this file: consider using gsl::span instead of std::span to guarantee runtime bounds safety (gsl.view).
#pragma warning(disable: 26821)

// Suppress specific warnings for this file: Don't use reinterpret_cast (type.1).
#pragma warning(disable: 26490)

std::string Helper::GetFileContent(__in const std::wstring& _filePath)
{
    std::filesystem::path filePath(_filePath);
    std::ifstream inputFile(filePath, std::ios::binary);

    if (!inputFile.is_open())
    {
        std::wcerr << L"[SecureApp] - Unable to open target file: " << filePath.wstring() << L"\n";
        return std::string();
    }

	// Read the entire file content into a string.
    std::string fileContent((std::istreambuf_iterator<char>(inputFile)), std::istreambuf_iterator<char>());

	// Remove UTF-8 BOM if present.
    if (fileContent.size() >= 3 &&
        static_cast<unsigned char>(fileContent[0]) == 0xEF &&
        static_cast<unsigned char>(fileContent[1]) == 0xBB &&
        static_cast<unsigned char>(fileContent[2]) == 0xBF) 
    {
        fileContent.erase(0, 3);
    }
    
	inputFile.close();

    return fileContent;
}

std::vector<std::wstring> Helper::RetrieverAllArguments(int argc, wchar_t** argv)
{
    if (!argv || argc != 4)
    {
        return std::vector<std::wstring>();
    }
    
    std::span<wchar_t* const> rawCommandLine{ argv, static_cast<size_t>(argc) };
    
    std::vector<std::wstring> args;
    args.reserve(rawCommandLine.size());

    for (const auto& arg : rawCommandLine)
    {
        args.emplace_back(arg);
	}

    return args;
}

SecurityLibraryHelper::SecurityLibraryHelper(__in const bool& _useProxy) noexcept
	: m_hModule(nullptr)
	, m_pCheckLicense(nullptr)
	, m_pEncryptInPlaceFile(nullptr)
	, m_pDecryptInPlaceFile(nullptr)
{
	// Determine which DLL to load based on the _useProxy flag.
	// If true, load the proxy DLL; otherwise, load the real DLL.

    if (_useProxy)
    {
        m_dllPath = L"SecureLib.dll";
    }
    else
    {
		m_dllPath = L"SecureLib-real.dll";
    }
}

bool SecurityLibraryHelper::LoadSecureDll()
{
    std::wcout << "[SecureApp] - Loading library: " << m_dllPath << std::endl;

	// Load the DLL that is located in the same directory as the executable.
	// In case, DLL proxy is used, it will load the SecureLib.dll.
	// Otherwise, it will load the SecureLib-real.dll.
	// Without DLL proxy, attacker can replace the SecureLib-real.dll with a malicious one, an it will be loaded instead.
    m_hModule = LoadLibraryW(m_dllPath.c_str());
    if (!m_hModule)
    {
        std::wcerr << L"[SecureApp] - Error: Could not load " << m_dllPath << ". Ensure it is in the same directory.\n";
        return false;
    }

    m_pCheckLicense = reinterpret_cast<CheckLicenseFunc>(GetProcAddress(m_hModule, "CheckLicense"));
	m_pEncryptInPlaceFile = reinterpret_cast<EncryptInPlaceFunc>(GetProcAddress(m_hModule, "SecureEncryptFileInPlace"));
    m_pDecryptInPlaceFile = reinterpret_cast<DecryptInPlaceFunc>(GetProcAddress(m_hModule, "SecureDecryptFileInPlace"));

    return true;
}

bool SecurityLibraryHelper::CallCheckLicense(__in const std::wstring& _licenseKey) const noexcept
{
    if (!m_pCheckLicense)
    {
		return false;
    }
    
    return m_pCheckLicense(_licenseKey);
}

bool SecurityLibraryHelper::CallEncryptInPlaceFile(__in const std::wstring& _path) const noexcept
{
    if (!m_pEncryptInPlaceFile)
    {
		return false;
    }
    
    return m_pEncryptInPlaceFile(_path);
}

bool SecurityLibraryHelper::CallDecryptInPlaceFile(__in const std::wstring& _path) const noexcept
{
    if (!m_pDecryptInPlaceFile)
    {
        return false;
    }

    return m_pDecryptInPlaceFile(_path);
}

SecurityLibraryHelper::~SecurityLibraryHelper()
{
	m_pCheckLicense = nullptr;
    m_pEncryptInPlaceFile = nullptr;
    m_pDecryptInPlaceFile = nullptr;
    
    if (m_hModule)
    {
        FreeLibrary(m_hModule);
        m_hModule = nullptr;
	}
}
