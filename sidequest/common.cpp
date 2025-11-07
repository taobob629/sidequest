#include "stdafx.h"
#include "common.h"

#include "atltime.h"

static HHOOK gHook=NULL;

std::string WString2String(const std::wstring& wstr)
{
	int len = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), wstr.size(), NULL, 0, NULL, NULL);
	char* buffer = new char[len + 1];
	memset(buffer, '\0', sizeof(char) * (len + 1));
	WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), wstr.size(), buffer, len, NULL, NULL);
	std::string result(buffer);
	delete[] buffer;
	return result;
}

std::wstring StringToWString(const std::string& str)
{
	int len = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, NULL, 0);
	wchar_t* wide = new wchar_t[len + 1];
	memset(wide, '\0', sizeof(wchar_t) * (len + 1));
	MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, wide, len);
	std::wstring w_str(wide);
	delete[] wide;
	return w_str;
}

//进程信息
int ScanProcess()
{
	PROCESSENTRY32 pe32;
	pe32.dwSize = sizeof(pe32);

	// 给系统内的所有进程拍一个快照
	HANDLE hProcessSnap = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hProcessSnap == INVALID_HANDLE_VALUE)
	{
		QLOG_ERR(L" CreateToolhelp32Snapshot调用失败！ \n");
		return -1;
	}

	// 遍历进程快照，轮流显示每个进程的信息
	BOOL bMore = ::Process32First(hProcessSnap, &pe32);
	while (bMore)
	{
		//QLOG_PRO(L"Process Name is :{0}，ID:{1}")<<pe32.szExeFile<<pe32.th32ProcessID;

		bMore = ::Process32Next(hProcessSnap, &pe32);
	}

	//清除掉snapshot对象
	::CloseHandle(hProcessSnap);

	return 0;
}

DWORD GetCurrentTick()
{
	CTime curTime = CTime::GetCurrentTime();

	return curTime.GetTime();
}

long GetTimeSpan(long start)
{
	CTime curTime = CTime::GetCurrentTime();
	long long curTick = (long long)curTime.GetTime();
	
	return curTick - start;
}

std::wstring GetTimeByTick(long tick)
{
	CTime ctime = tick;
	
	return ctime.Format(_T("%Y-%m-%d %H:%M:%S"));
}

void PlayWav(int key) 
{
	string wav = netfish::SysCfg::getInstance()->get_sound_map()[key];
	wstring wwav = StringToWString(wav);
	wstring wav_path = ui::GlobalManager::GetResourcePath() + L"netfish\\" + wwav;
	PlaySound(wav_path.c_str(), NULL, SND_FILENAME | SND_ASYNC);
}

std::string GetFileNameByUrl(std::string& url)
{
	int position = url.find_last_of("/");

	if (position == url.npos) {
		return std::string();
	}

	return url.substr(position + 1);
}

//std::wstring GetDownloadDir()
//{
//	return ui::GlobalManager::GetResourcePath() + L"netfish\\download";
//}

bool IsFilePathExist(std::wstring filepath_in, bool is_directory)
{
	const DWORD file_attr = ::GetFileAttributesW(filepath_in.c_str());
	if (file_attr != INVALID_FILE_ATTRIBUTES)
	{
		if (is_directory)
			return (file_attr & FILE_ATTRIBUTE_DIRECTORY) != 0;
		else
			return true;
	}
	return false;
}


bool CreateCacheDir() {
	wchar_t szPath[MAX_PATH];

	bool ret = ::SHGetSpecialFolderPath(
		NULL,
		szPath,
		CSIDL_APPDATA,
		true
	);
	if (ret) {
		//create netfish
		std::wstring netfish_dir = std::wstring(szPath) + L"\\netfish";
		if (!IsFilePathExist(netfish_dir, true)) {
			ret = CreateDirectory(netfish_dir.c_str(), NULL);
		}

		if (ret) {
			std::wstring download_dir = std::wstring(szPath) + L"\\netfish\\download";
			if (!IsFilePathExist(download_dir, true)) {
				ret = CreateDirectory(download_dir.c_str(), NULL);
			}
		}
	}

	if (ret)
		return true;

	return false;
}

std::wstring GetDownloadDir() {
	wchar_t szPath[MAX_PATH];
	bool ret = ::SHGetSpecialFolderPath(
		NULL,
		szPath,
		CSIDL_APPDATA,
		true
	);
	
	std::wstring download_dir = std::wstring(szPath) + L"\\netfish\\download";

	if (!IsFilePathExist(download_dir, true)) {
		return L"";
	}


	return download_dir;
}

std::wstring GetCacheDir() {
	wchar_t szPath[MAX_PATH];
	bool ret = ::SHGetSpecialFolderPath(
		NULL,
		szPath,
		CSIDL_APPDATA,
		true
	);

	std::wstring cache_dir = std::wstring(szPath) + L"\\netfish";

	if (!IsFilePathExist(cache_dir, true)) {
		return L"";
	}


	return cache_dir;
}

std::wstring GetAppSpecialResourcePath() {
	wchar_t szPath[MAX_PATH];
	bool ret = ::SHGetSpecialFolderPath(
		NULL,
		szPath,
		CSIDL_PROGRAM_FILES,
		true
	);
	std::wstring wResPath = std::wstring(szPath) + L"\\netfish\\";
	return wResPath;
}

std::wstring GetMemberPhoto() {
	return GetDownloadDir() + L"\\member_header.png";
}


BOOL  ShutDown(int type)
{
	HANDLE hToken;
	if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken))
		return(FALSE);

	// 获取关闭特权的LUID
	TOKEN_PRIVILEGES tkp;
	LookupPrivilegeValue(NULL, SE_SHUTDOWN_NAME, &tkp.Privileges[0].Luid);

	tkp.PrivilegeCount = 1;  // one privilege to set    
	tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

	// 获取此过程的关闭特权。
	AdjustTokenPrivileges(hToken, FALSE, &tkp, 0, (PTOKEN_PRIVILEGES)NULL, 0);

	if (GetLastError() != ERROR_SUCCESS)
	{
		CloseHandle(hToken);
		return FALSE;
	}

	//DWORD uFlags = EWX_SHUTDOWN | EWX_FORCE; // 关机
	//DWORD uFlags = EWX_LOGOFF | EWX_FORCE; // 注销
	//DWORD uFlags = EWX_REBOOT | EWX_FORCE; // 重启
	DWORD uFlags = EWX_SHUTDOWN | EWX_FORCE; // 关机
	if (type == PC_Reboot)
	{
		uFlags = EWX_REBOOT | EWX_FORCE;
	}
	if (!ExitWindowsEx(uFlags,
		SHTDN_REASON_MAJOR_OPERATINGSYSTEM |
		SHTDN_REASON_MINOR_UPGRADE |
		SHTDN_REASON_FLAG_PLANNED))
	{
		CloseHandle(hToken);
		return FALSE;
	}

	// 关闭成功
	return TRUE;
}

void StartProcess(const char *procName) {
	STARTUPINFOA si;
	//进程对象
	PROCESS_INFORMATION pi;
	//初始化
	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	//构造cmd执行守护进程的字符串
	char pCmd[MAX_PATH] = { 0 };
	strcat_s(pCmd, "cmd /c ");
	strcat_s(pCmd, procName);

	if (_access(procName, 0) != -1)
	{
		//创建子进程，判断是否执行成功

		if (!CreateProcessA(NULL, pCmd, NULL, NULL, TRUE, HIGH_PRIORITY_CLASS | CREATE_NO_WINDOW, NULL, NULL, &si, &pi))
		{
			cout << "守护进程启动失败，程序即将退出" << endl;
			return;
		}
		DWORD RET = WaitForSingleObject(pi.hProcess, INFINITE);
		//如果退出了
		//关闭进程和句柄
		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);
	}
	else
	{
		cout << "守护程序不存在" << endl;
	}
}
BOOL  ShutDownEx(int type)
{
	if (type == PC_Reboot)
	{
		StartProcess("G:\\Windows\\sidequest\\sidequest_rb.exe");
	}
	else 
	{
		StartProcess("G:\\Windows\\sidequest\\sidequest_pw.exe");
	}
		
	return true;
}

LRESULT CALLBACK keyProc(int nCode, WPARAM wParam, LPARAM lParam)
{
	//在WH_KEYBOARD_LL模式下lParam 是指向KBDLLHOOKSTRUCT类型地址
	KBDLLHOOKSTRUCT *pkbhs = (KBDLLHOOKSTRUCT *)lParam;
	//如果nCode等于HC_ACTION则处理该消息，如果小于0，则钩子子程就必须将该消息传递给 CallNextHookEx
	//if (nCode == HC_ACTION){
	/*if (pkbhs->vkCode == VK_ESCAPE && GetAsyncKeyState(VK_CONTROL) & 0x8000 && GetAsyncKeyState(VK_SHIFT) & 0x8000) {
		return 1;
	}
	else if (pkbhs->vkCode == VK_ESCAPE && GetAsyncKeyState(VK_CONTROL) & 0x8000) {
		qDebug() << "Ctrl+Esc";
		return 1;
	}
	else if (pkbhs->vkCode == VK_TAB && pkbhs->flags & LLKHF_ALTDOWN) {
		qDebug() << "Alt+Tab";
		return 1;
	}
	else if (pkbhs->vkCode == VK_ESCAPE && pkbhs->flags &LLKHF_ALTDOWN) {
		qDebug() << "Alt+Esc";
		return 1;
	}
	else if (pkbhs->vkCode == VK_LWIN || pkbhs->vkCode == VK_RWIN) {
		qDebug() << "LWIN/RWIN";
		return 1;
	}
	else if (pkbhs->vkCode == VK_F4 && pkbhs->flags & LLKHF_ALTDOWN) {
		qDebug() << "Alt+F4";
		return 1;
	}*/


	if (pkbhs->vkCode == VK_TAB && ((GetAsyncKeyState(VK_LWIN) & 0x8000) || (GetAsyncKeyState(VK_RWIN) & 0x8000))) {
		return 1;
	}
	else if (pkbhs->vkCode == VK_LWIN || pkbhs->vkCode == VK_RWIN) {
		return 1;
	}
	else if (pkbhs->vkCode == VK_TAB && pkbhs->flags & LLKHF_ALTDOWN) {
		return 1;
	}
	
	return CallNextHookEx(gHook, nCode, wParam, lParam);
}


void SetHook()
{
	gHook = SetWindowsHookEx(WH_KEYBOARD_LL, keyProc, GetModuleHandle(NULL), 0);
}

void UnHook()
{
	UnhookWindowsHookEx(gHook);
}

DWORD getProcessId(LPCTSTR lpProcessName)
{
	DWORD dwRet = 0;
	HANDLE hSnapShot = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hSnapShot == INVALID_HANDLE_VALUE)
	{
		_tprintf(_T("\n获得进程快照失败,返回的GetLastError():%d"), ::GetLastError());
		return dwRet;
	}

	PROCESSENTRY32 pe32;//声明进程入口对象 
	pe32.dwSize = sizeof(PROCESSENTRY32);//填充进程入口对象大小 
	::Process32First(hSnapShot, &pe32);//遍历进程列表 
	do
	{
		if (!lstrcmp(pe32.szExeFile, lpProcessName))//查找指定进程名的PID 
		{
			dwRet = pe32.th32ProcessID;
			break;
		}
	} while (::Process32Next(hSnapShot, &pe32));
	::CloseHandle(hSnapShot);
	return dwRet;
}
