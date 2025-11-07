// Windows 头文件
#include <windows.h>
// C 运行时头文件
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>
#include <thread>
#include <stdio.h>
#include <Windows.h>
#include <io.h> 
#include <iostream>
#include <string>
#include <shellapi.h>
#include <Psapi.h>
#include <shlobj.h>
#include "tlhelp32.h"

#pragma  comment(lib,"Psapi.lib")

using namespace std;

//定义路径最大程度
#define MAX_PATH 4096
//定义守护进程名称
#define DEAMON_DB "G:\\Windows\\sidequest\\AmdGraphic.exe"

#define DEAMON "G:\\Windows\\sidequest\\IntelGraphic.exe"
//定义应用进程路径
#define DEAMON_APP "G:\\Windows\\sidequest\\elixiresports.exe"
//定义配置文件路径
#define APPCFG "G:\\Windows\\sidequest\\resources\\themes\\default\\sidequest\\appcfg.xml"
//#define DEAMON_APP "mibclient.exe"
//定义写入的注册表路径
#define SELFSTART_REGEDIT_PATH "Software\\Microsoft\\Windows\\CurrentVersion\\Run\\"

#define PC_Reboot    1
//static FILE *g_fd;

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

bool EnableDebugPrivilege();
extern int GetProcessState(DWORD dwProcessID);
extern int IsThreadSuspend(DWORD dwProcessID, DWORD dwThreadID);
extern int SuspendProcess(DWORD dwProcessID, BOOL fSuspend);

typedef NTSTATUS(__cdecl *fnRtlSetProcessIsCritical)(IN  BOOLEAN  NewValue, OUT PBOOLEAN OldValue OPTIONAL, IN  BOOLEAN  CheckFlag);
fnRtlSetProcessIsCritical pRtlSetProcessIsCritical;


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

//设置本身开机自启动
BOOL SetSelfStart()
{
	//获取程序完整名称
	char pName[MAX_PATH] = { 0 };
	GetModuleFileNameA(NULL, pName, MAX_PATH);

	//在注册表中写入启动信息
	HKEY hKey = NULL;
	LONG lRet = NULL;
	lRet = RegOpenKeyExA(HKEY_LOCAL_MACHINE, SELFSTART_REGEDIT_PATH, 0, KEY_ALL_ACCESS, &hKey);

	//判断是否成功
	if (lRet != ERROR_SUCCESS)
	{
		return FALSE;
	}

	lRet = RegSetValueExA(hKey, "sq_deamon", 0, REG_SZ, (const unsigned char*)pName, strlen(pName) + sizeof(char));

	//判断是否成功
	if (lRet != ERROR_SUCCESS)
	{
		return FALSE;
	}

	//关闭注册表
	RegCloseKey(hKey);
	return TRUE;
}
//查看指定进程名是否存在
BOOL IsProcessExist(LPCTSTR lpName, DWORD* nPid) {
	DWORD aProcId[1024], dwProcCnt, dwModCnt;
	HMODULE hMod;
	TCHAR szPath[MAX_PATH];

	if (!EnumProcesses(aProcId, sizeof(aProcId), &dwProcCnt)) {
		return FALSE;
	}
	for (DWORD i = 0; i < dwProcCnt; ++i)
	{
		HANDLE hProc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, aProcId[i]);
		if (NULL != hProc)
		{
			if (EnumProcessModules(hProc, &hMod, sizeof(hMod), &dwModCnt))
			{
				GetModuleBaseName(hProc, hMod, szPath, MAX_PATH);
				if (0 == lstrcmpi(szPath, lpName))
				{
					*nPid = aProcId[i];
					CloseHandle(hProc);
					return TRUE;
				}
				
			}
			CloseHandle(hProc);
		}
	}
	return FALSE;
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
			return ;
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

///< 枚举窗口参数
typedef struct
{
	HWND    hwndWindow;     // 窗口句柄
	DWORD   dwProcessID;    // 进程ID
}EnumWindowsArg;

///< 枚举窗口回调函数
BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam)
{
	EnumWindowsArg *pArg = (EnumWindowsArg *)lParam;
	DWORD  dwProcessID = 0;
	// 通过窗口句柄取得进程ID
	::GetWindowThreadProcessId(hwnd, &dwProcessID);
	if (dwProcessID == pArg->dwProcessID)
	{
		pArg->hwndWindow = hwnd;
		// 找到了返回FALSE
		return FALSE;
	}
	// 没找到，继续找，返回TRUE
	return TRUE;
}


HWND GetWindowHwndByPID(DWORD dwProcessID)
{

	HWND hwndRet = NULL;
	EnumWindowsArg ewa;
	ewa.dwProcessID = dwProcessID;
	ewa.hwndWindow = NULL;
	EnumWindows(EnumWindowsProc, (LPARAM)&ewa);
	if (ewa.hwndWindow)
	{
		hwndRet = ewa.hwndWindow;
	}
	return hwndRet;
}

void StartService(const char* serviceName)
{
	ShellExecuteA(NULL, "open", "sc.exe", "create SystemService binpath= C:\\mibclient\\SystemService.exe type= share start= auto displayname= SystemService", NULL, SW_SHOW);
	ShellExecuteA(NULL,"open", "sc.exe", "start SystemService", NULL, SW_SHOW);
}

void AppDeamonTask() {
	bool isTopHide = false;
	int countSidequest = 0;
	while (1) {
		DWORD nPid = 0;

		nPid = getProcessId(L"elixiresports.exe");
		if (nPid > 0) {
			int state = GetProcessState(nPid);
			if (state != 0) {
				SuspendProcess(nPid, FALSE);
			}
			countSidequest = 0;
		}
		else {
			countSidequest++;
		}
		

		nPid = getProcessId(L"AmdGraphic.exe");
		if (nPid > 0)
		{
			int state = GetProcessState(nPid);
			if (state != 0) {
				SuspendProcess(nPid, FALSE);
			}
		}

		//判断如果超过3分钟都没有检测到应用程序，则自动重启
		if (countSidequest > 1800) {
			//重启
			ShutDown(1);
		}

		//检测文件是否已经被粉碎掉
		if (0 != _access(DEAMON, 0) || 0 != _access(DEAMON_APP, 0) || 0 != _access(DEAMON_DB, 0) || 0 != _access(APPCFG,0)) {
			//文件不存在
			ShutDown(1);
		}
		
		Sleep(100);
	}
}

//平台服务远程控制
//获取本机ip,及门店id,向平台查询控制命令


int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR    lpCmdLine,
	_In_ int       nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	/*g_fd = fopen("D:\\sq_deamon.txt", "w");*/

	/*while (1) {
		DWORD nPid = 0;

		nPid = getProcessId(L"mibclient.exe");
		int state = GetProcessState(nPid);
		if (state != 0) {
			SuspendProcess(nPid, FALSE);
		}
		nPid = getProcessId(L"SystemProcess.exe");
		int state = GetProcessState(nPid);
		if (state != 0) {
			SuspendProcess(nPid, FALSE);
		}

		Sleep(100);
	}

	return 0;*/

	std::thread deamon_app(AppDeamonTask);


	/* 1.设计一个窗口类 */
	WNDCLASSEX wcex;
	wcex.cbSize = sizeof(WNDCLASSEX);
	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;
	wcex.lpfnWndProc = WndProc;
	wcex.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wcex.lpszMenuName = NULL;
	wcex.lpszClassName = L"classname";
	wcex.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

	/* 2.注册这个窗口类 */
	if (RegisterClassEx(&wcex) == ((ATOM)0))
	{
		MessageBox(NULL, L"注册窗口类失败!", L"错误", MB_YESNO | MB_ICONERROR);
		exit(-1);
	}

	/* 3.创建窗口 */
	//HWND hWnd = CreateWindowEx(NULL, L"classname", L"test", WS_OVERLAPPEDWINDOW, 1, 1, 1, 1, NULL, NULL, hInstance, NULL);
	HWND hWnd = CreateWindowEx(WS_EX_TOOLWINDOW |
		WS_EX_NOACTIVATE |
		WS_EX_TRANSPARENT |
		WS_EX_LAYERED |
		WS_EX_TOPMOST,
		L"classname",
		L"test",
		WS_POPUP,
		0, 0, 0, 0,
		NULL,
		NULL,
		hInstance,
		nullptr);
	if (hWnd == NULL)
	{
		MessageBox(NULL, L"创建窗口失败!", L"错误", MB_YESNO | MB_ICONERROR);
		exit(-1);
	}


	/* 4.更新显示窗口 */
	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);

	//5.应用监控

	EnableDebugPrivilege();

	HMODULE  hNtdll = GetModuleHandle(TEXT("ntdll.dll"));
	if (hNtdll)
	{
		pRtlSetProcessIsCritical = (fnRtlSetProcessIsCritical)GetProcAddress(hNtdll, "RtlSetProcessIsCritical");
		if (pRtlSetProcessIsCritical)
		{
			pRtlSetProcessIsCritical(TRUE, NULL, FALSE);
		}
	}

	//配置开机自启动
	//SetSelfStart();

	/* 6.应用程序消息循环 */
	MSG msg = { 0 };
	BOOL bRet;
	/* GetMessage 发生错误会返回-1 */
	while ((bRet = GetMessage(&msg, NULL, 0, 0)) != 0)
	{
		if (bRet != -1)
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
	//fclose(g_fd);

	//deamon_app.join();

	return 0;
}


bool EnableDebugPrivilege()
{
	HANDLE hToken;
	LUID sedebugnameValue;
	TOKEN_PRIVILEGES tkp;
	if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken))
	{
		return   false;
	}
	if (!LookupPrivilegeValue(NULL, SE_DEBUG_NAME, &sedebugnameValue))
	{
		CloseHandle(hToken);
		return false;
	}
	tkp.PrivilegeCount = 1;
	tkp.Privileges[0].Luid = sedebugnameValue;
	tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	if (!AdjustTokenPrivileges(hToken, FALSE, &tkp, sizeof(tkp), NULL, NULL))
	{
		CloseHandle(hToken);
		return false;
	}
	return true;
}

/* 应用程序消息处理回调函数 */
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message) {
	case WM_ENDSESSION:
		if (pRtlSetProcessIsCritical)
		{
			pRtlSetProcessIsCritical(FALSE, NULL, FALSE);
		}
		//fwrite("WM_ENDSESSION :restart or poweroff", 1, strlen("WM_ENDSESSION :restart or poweroff"), g_fd);// 处理重启逻辑
		//fflush(g_fd);
		break;
	case WM_QUERYENDSESSION:
		
		//if (lParam == ENDSESSION_LOGOFF || lParam == ENDSESSION_CLOSEAPP) {// 系统正在关机或注销用户
		//	printf("11111111111111111");	
		//	fwrite("ENDSESSION_LOGOFF", 1, strlen("ENDSESSION_LOGOFF"), g_fd);// 处理关机逻辑
		//	fflush(g_fd);
		//}
		//else if (lParam == ENDSESSION_CRITICAL) {  // 系统正在重启
		//	printf("2222222222222222222222");		
		//	fwrite("ENDSESSION_CRITICAL", 1, strlen("ENDSESSION_CRITICAL"), g_fd);// 处理重启逻辑
		//	fflush(g_fd);

		//}
		//fwrite("restart or poweroff", 1, strlen("restart or poweroff"), g_fd);// 处理重启逻辑
		//fflush(g_fd);

		// 根据需要处理其他可能的情况
		break;
		// 其他消息处理...
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}
	
	return 0;
}
