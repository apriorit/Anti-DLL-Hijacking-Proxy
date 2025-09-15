#include "pch.h"
#include "DllLockGuard.h"

DllLockGuard::DllLockGuard(__in const std::wstring& dllPath)
	: m_hFile(INVALID_HANDLE_VALUE)
{
	// Open the DLL file with read access only mode.
	// This prevents deletion or modification while work with DLL.
	m_hFile = CreateFileW(
		dllPath.c_str(),
		GENERIC_READ,
		FILE_SHARE_READ,
		nullptr,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		nullptr);
	if (m_hFile == INVALID_HANDLE_VALUE)
	{
		throw std::runtime_error("Failed to open DLL file for locking. Error: " + std::to_string(GetLastError()));
	}

	// Lock the entire DLL file to prevent other processes from writing to or deleting it while we are using it.
	OVERLAPPED overlapped = { 0 };
	if (!LockFileEx(
		m_hFile,
		LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY,
		0,
		MAXDWORD,
		MAXDWORD,
		&overlapped))
	{
		CloseHandle(m_hFile);
		m_hFile = INVALID_HANDLE_VALUE;

		throw std::runtime_error("Failed to lock DLL file. It may be in use by another process. Error: " + std::to_string(GetLastError()));
	}
}

DllLockGuard::~DllLockGuard()
{
	if (m_hFile != INVALID_HANDLE_VALUE) 
	{
		OVERLAPPED overlapped = { 0 };
		UnlockFileEx(m_hFile, 0, MAXDWORD, MAXDWORD, &overlapped);

		CloseHandle(m_hFile);
		m_hFile = INVALID_HANDLE_VALUE;
	}
}
