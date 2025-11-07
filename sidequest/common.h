#pragma once
enum {
	PC_Reboot = 1,
	PC_PowerOff = 2,
};
std::string WString2String(const std::wstring& wstr);

std::wstring StringToWString(const std::string& str);

int ScanProcess();

DWORD GetCurrentTick();

long GetTimeSpan(long start);

std::wstring GetTimeByTick(long tick);

void PlayWav(int key);

std::string GetFileNameByUrl(std::string& url);

//std::wstring GetDownloadDir();

bool IsFilePathExist(std::wstring filepath_in, bool is_directory);

bool CreateCacheDir();

std::wstring GetDownloadDir();

std::wstring GetCacheDir();

std::wstring GetAppSpecialResourcePath();

std::wstring GetMemberPhoto();

BOOL  ShutDown(int type);

BOOL  ShutDownEx(int type);

void SetHook();

void UnHook();

DWORD getProcessId(LPCTSTR lpProcessName);
