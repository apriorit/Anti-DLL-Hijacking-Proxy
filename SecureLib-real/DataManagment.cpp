#include "pch.h"
#include "DataManagment.h"

// Suppress specific warnings for this file: Prefer to use gsl::at() instead of unchecked subscript operator (bounds.4).
#pragma warning(disable: 26446)

// Suppress specific warnings for this file: Don't use a static_cast for arithmetic conversions. Use brace initialization, gsl::narrow_cast or gsl::narrow (type.1).
#pragma warning(disable: 26472)

// Suppress specific warnings for this file: Only index into arrays using constant expressions (bounds.2).
#pragma warning(disable: 26482)

// XOR key for simple encryption/decryption.
static constexpr uint8_t XOR_KEY = 0xAC;

bool SecureEncryptFileInPlace(__in const std::wstring& filePath)
{
    std::filesystem::path path(filePath);

    std::fstream file(path, std::ios::in | std::ios::out | std::ios::binary);
    if (!file.is_open())
    {
        std::cerr << "[SecureLib-real] - Failed: Unable to open file. Error: " << GetLastError() << std::endl;
        return false;
    }

	// Processes the file in chunks to handle large files. Defined 64KB chunk size.
    constexpr size_t kChunkSize = 64 * 1024;

	// Buffer to hold file data.
    std::vector<char> buffer(kChunkSize);

    while (true)
    {
		// Retrive the start position of the chunk.
        const std::streampos startChunkPos = file.tellg();

        if (startChunkPos == std::streampos(-1))
        {
            // Nothing more to read.
            break; 
        }

        file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        if (file.bad())
        {
            std::cerr << "[SecureLib-real] - Failed: Error reading from file. Error: " << GetLastError() << std::endl;
            return false;
        }

        const std::streamsize bytesRead = file.gcount();
        if (bytesRead <= 0)
        {
            // Nothing more to read.
            break;
        }

        // Encrypt only the bytes actually read
        for (std::streamsize i = 0; i < bytesRead; ++i)
        {
            unsigned char symbol = static_cast<unsigned char>(buffer[i]);
            symbol ^= XOR_KEY;
            buffer[i] = static_cast<char>(symbol);
        }

        // It is important to clear flags set by read before seeking/writing.
		// Otherwise, the write might be skipped if eofbit is set.
        file.clear();

        file.seekp(startChunkPos);
        file.write(buffer.data(), bytesRead);
        file.flush();
        
		// It is important to clear flags set by write before seeking/reading.
		// Otherwise, the next read might be skipped if failbit is set.
        file.clear();

        file.seekg(startChunkPos + bytesRead);
    }

    file.close();

    return true;
}

bool SecureDecryptFileInPlace(__in const std::wstring& filePath)
{
    return SecureEncryptFileInPlace(filePath);
}

bool CheckLicense(__in const std::wstring& licenseKey) noexcept
{
	return L"SECRET-KEY-APRIORIT" == licenseKey;
}
