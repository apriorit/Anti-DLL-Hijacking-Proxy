#pragma once

class DllLockGuard
{
public:
	explicit DllLockGuard(__in const std::wstring& dllPath);
	~DllLockGuard();

	inline [[nodiscard]] HANDLE get() const noexcept { return m_hFile; }

	DllLockGuard(const DllLockGuard&) = delete;
	DllLockGuard& operator=(const DllLockGuard&) = delete;
	DllLockGuard(DllLockGuard&& other) = delete;
	DllLockGuard& operator=(DllLockGuard&& other) = delete;

private:
	HANDLE m_hFile;
};

