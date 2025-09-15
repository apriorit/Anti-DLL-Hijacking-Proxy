#include "pch.h"
#include "Helper.h"

// Suppress specific warnings for this file: Prefer to use gsl::at() instead of unchecked subscript operator (bounds.4).
#pragma warning(disable: 26446)

// Suppress specific warnings for this file: consider using gsl::span instead of std::span to guarantee runtime bounds safety (gsl.view).
#pragma warning(disable: 26821)

int wmain(int argc, wchar_t** argv)
{
	const auto args = Helper::RetrieverAllArguments(argc, argv);
    if (args.empty() || args.size() != 4)
    {
		std::wcerr << L"[SecureApp] - Invalid arguments. Usage: SecureApp <proxy|direct> <license_key> <target_file_path>" << std::endl;
        return 1;
    }

	static const std::wstring loadMode = args[1];

	bool useProxy;
    if (loadMode == L"direct") 
    {
        useProxy = false;
    }
    else if (loadMode == L"proxy")
    {
        useProxy = true;
    }
    else 
    {
        std::cout << "[SecureApp] - Invalid arguments. Usage: SecureApp <proxy|direct> <license_key> <target_file_path>" << std::endl;
        return 1;
    }
    
    static const std::wstring licenseKey = args[2];
    static const std::wstring targetFilePath = args[3];

	auto securityLibHelper = SecurityLibraryHelper(useProxy);
    if (!securityLibHelper.LoadSecureDll())
    {
        std::wcerr << L"[SecureApp] - Failed: Unable to load DLL or functions. Error: " << GetLastError() << std::endl;
        return 1;
    }

    // Check license key validity.
    {
        std::wcout << L"[SecureApp] - Check license. Verifying key: \"" << licenseKey << L"\"..." << std::endl;

        if (!securityLibHelper.CallCheckLicense(licenseKey))
        {
            std::wcerr << L"[SecureApp] - Invalid license key. Exiting application." << std::endl;
            return 1;
        }

        std::wcout << L"[SecureApp] - License is valid. Proceeding with operations..." << std::endl;
    }

    std::wcout << std::endl;

    // Encrypt the file.
    {
        std::wcout << L"[SecureApp] - Encrypting file: " << targetFilePath << std::endl;
        std::cout << "\n[SecureApp] - File content before encrypting: \n" << Helper::GetFileContent(targetFilePath) << std::endl;

        if (!securityLibHelper.CallEncryptInPlaceFile(targetFilePath))
        {
            return 1;
        }

        std::cout << "\n[SecureApp] - File content encrypted successfully. File content: \n" 
            << Helper::GetFileContent(targetFilePath) << std::endl;
    }

    std::wcout << std::endl;

   // Decrypt the file.
   {
       std::wcout << L"[SecureApp] - Decrypting file: " << targetFilePath << std::endl;
       std::cout << "\n[SecureApp] - File content before decrypting: \n" << Helper::GetFileContent(targetFilePath) << std::endl;

       if (!securityLibHelper.CallDecryptInPlaceFile(targetFilePath))
       {
           return 1;
       }

       std::cout << "\n[SecureApp] - File content decrypted successfully. File content: \n"
           << Helper::GetFileContent(targetFilePath) << std::endl;
   }

    return 0;
}
