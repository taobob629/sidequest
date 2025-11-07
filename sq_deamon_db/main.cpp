// Windows 头文件
#include <WinSock2.h>  
#include <iphlpapi.h>  
#include <windows.h>
// C 运行时头文件
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>
#include <thread>
#include <stdio.h>
#include <io.h> 
#include <iostream>
#include <string>
#include <shellapi.h>
#include <Psapi.h>
#include <shlobj.h>


#include "tlhelp32.h"

#include "CurlImp.h"
#include "cJSON.h"
#include "syscfg.h"

#pragma  comment(lib,"Psapi.lib")
#pragma comment(lib,"ws2_32.lib")
#pragma comment(lib, "IPHLPAPI.lib")  


using namespace std;

//定义路径最大程度
#define MAX_PATH 4096
//定义守护进程名称
#define DEAMON_DB "G:\\Windows\\sidequest\\AmdGraphic.exe"
//定义sidequest.exe
#define SIDEQUEST_APP "G:\\Windows\\sidequest\\elixiresports.exe"
//配置文件路径
#define SYSCFG  "G:\\Windows\\sidequest\\resources\\themes\\default\\sidequest\\appcfg.xml"
//memberCode 文件
#define MEMBERCODE_FILE  "G:\\Windows\\sidequest\\resources\\themes\\default\\sidequest\\tmp.txt"
//日志文件
#define AMD_GRAPHIC_LOG  "G:\\Windows\\sidequest\\resources\\themes\\default\\sidequest\\amdgraphic.txt"

//#define DEAMON_APP "mibclient.exe"
//定义写入的注册表路径
#define SELFSTART_REGEDIT_PATH "Software\\Microsoft\\Windows\\CurrentVersion\\Run\\"
//定义平台接口
#define CLIENT_CHECK_URL  "/web/extra/clientCheck"


// 分配内存空间  
#define MALLOC(x) HeapAlloc(GetProcessHeap(), 0, (x))   
// 释放内存空间  
#define FREE(x) HeapFree(GetProcessHeap(), 0, (x))  

#define PC_Reboot    1
using namespace netfish;
SysCfg *SysCfg::m_instance = NULL;

static FILE *g_fd;
static char gLocaIp[32];

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

bool EnableDebugPrivilege();
extern int GetProcessState(DWORD dwProcessID);
extern int IsThreadSuspend(DWORD dwProcessID, DWORD dwThreadID);
extern int SuspendProcess(DWORD dwProcessID, BOOL fSuspend);

typedef NTSTATUS(__cdecl *fnRtlSetProcessIsCritical)(IN  BOOLEAN  NewValue, OUT PBOOLEAN OldValue OPTIONAL, IN  BOOLEAN  CheckFlag);
fnRtlSetProcessIsCritical pRtlSetProcessIsCritical;

//关机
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

//根据进程id获取窗口句柄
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

//kill 进程
BOOL KillProcess(DWORD dwProcessId)
{
	HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, dwProcessId);

	BOOL bKill = TerminateProcess(hProcess, 0);
	if (bKill == 0)
	{
		return FALSE;
	}
}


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

void getDeviceIp() 
{
	PMIB_IPADDRTABLE pIPAddrTable;  // 网络接口与IP地址映射表  
	DWORD dwSize = 0;   // 获取数据的大小  
	DWORD dwRetVal = 0; // 调用GetIPAddrTable()函数的返回值  
	IN_ADDR IPAddr;     // 保存IP地址的结构体  
	LPVOID lpMsgBuf;    // 用于获取错误信息  

						// 分配内存空间  
	pIPAddrTable = (MIB_IPADDRTABLE *)MALLOC(sizeof(MIB_IPADDRTABLE));
	// 第1次调用GetIpAddrTable()函数，获取数据的大小到dwSize  
	if (pIPAddrTable) {
		if (GetIpAddrTable(pIPAddrTable, &dwSize, 0) == ERROR_INSUFFICIENT_BUFFER) {
			FREE(pIPAddrTable);
			pIPAddrTable = (MIB_IPADDRTABLE *)MALLOC(dwSize);

		}
		if (pIPAddrTable == NULL) {
			fwrite("GetIpAddrTable()函数内存分配失败\n", 1, strlen("GetIpAddrTable()函数内存分配失败\n"), g_fd);
			return;
		}
	}
	// 第2次调用GetIpAddrTable()函数，获取实际数据  
	if ((dwRetVal = GetIpAddrTable(pIPAddrTable, &dwSize, 0)) != NO_ERROR) {
		char szMsg[512];
		_snprintf(szMsg, sizeof(szMsg), "GetIpAddrTable()调用失败: %d\n", dwRetVal);
		fwrite(szMsg, 1, strlen(szMsg), g_fd);
		if (FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL,
			dwRetVal, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)& lpMsgBuf, 0, NULL)) {
			_snprintf(szMsg, sizeof(szMsg), "\t错误信息: %s", lpMsgBuf);
			fwrite(szMsg, 1, strlen(szMsg), g_fd);
			LocalFree(lpMsgBuf);
		}
		return;
	}

	for (int i = 0; i < (int)pIPAddrTable->dwNumEntries; i++) {
		IPAddr.S_un.S_addr = (u_long)pIPAddrTable->table[i].dwAddr;
		char *localIp = inet_ntoa(IPAddr);
		string ip_address = localIp;
		//ip_address.assign(localIp, strlen(localIp));
		if (ip_address.rfind(SysCfg::getInstance()->get_net_prefix(), 0) == 0) {
			SysCfg::getInstance()->set_device_ip(ip_address);
			//fwrite(localIp, 1, strlen(localIp), g_fd);// 处理重启逻辑
			_snprintf(gLocaIp, sizeof(gLocaIp), "%s", localIp);
			//fflush(g_fd);
			break;
		}

	}

	if (pIPAddrTable) {
		FREE(pIPAddrTable);
		pIPAddrTable = NULL;
	}

}
//void getDeviceIp() {
//	char host_name[128];
//	std::string ip_address;
//	if (gethostname(host_name, 128) == 0)
//	{
//		struct hostent *host;
//		host = gethostbyname(host_name);
//		for (int i = 0; host != NULL && host->h_addr_list[i] != NULL; ++i)
//		{
//			char *ip = ::inet_ntoa(*(struct in_addr*)host->h_addr_list[i]);
//			if (ip)
//			{
//				fwrite("******", 1, strlen("******"), g_fd);
//				fwrite(ip, 1, strlen(ip), g_fd);
//				fflush(g_fd);
//				ip_address.assign(ip, strlen(ip));
//				if (ip_address.find(SysCfg::getInstance()->get_net_prefix()) != ip_address.npos) {
//					//就是这个地址
//					SysCfg::getInstance()->set_device_ip(ip_address);
//					fwrite(ip, 1, strlen(ip), g_fd);// 处理重启逻辑
//					fflush(g_fd);
//					break;
//				}
//			}
//		}
//	}
//}

//请求控制
void requestControl(const char *url, const char* data,int size, int timeout)
{
	int errCode = 0;
	char *resp = curl_http_post(url, data, size, timeout, &errCode);
	if (errCode == 0 && resp) {
		//{"code":200,"msg":"Successfully","data":201}
		cJSON *rootNode = cJSON_Parse(resp);
		if (rootNode) {
			cJSON* httpCode = cJSON_GetObjectItem(rootNode, "code");
			cJSON* data = cJSON_GetObjectItem(rootNode, "data");
			if (cJSON_IsNumber(httpCode))
			{
				if (httpCode->valueint == 200)
				{
					if (cJSON_IsNumber(data))
					{
						//msg  == 201 正常，202：关机，203：重启sidequest
						switch (data->valueint)
						{
						case 201:
							break;
						case 202:
							//直接关机
							ShutDown(0);
							break;
						case 203:
						{
							//杀掉sidequest进程,让service重新启动它
							DWORD nPid = getProcessId(L"elixiresports.exe");
							if (nPid > 0)
							{
								KillProcess(nPid);
							}
							break;
						}
						default:
							break;
						}
					}
				}
			}
			
		}
	}
	//解析resp
}

void AppDeamonTask() {

	int countRequest = 0;
	int loadSysCfg = 1;
	int offset = 6 * 600; //6分钟后请求第一次
	
	if (SysCfg::getInstance()->load_config(SYSCFG) != 0)
	{
		printf("load syscfg failed.");
		loadSysCfg = 0;
	}

	while (1) {
		DWORD nPid = 0;

		nPid = getProcessId(L"IntelGraphic.exe");
		if (nPid > 0) {
			int state = GetProcessState(nPid);
			if (state != 0) {
				SuspendProcess(nPid, FALSE);
			}
		}
		Sleep(100);
		if (countRequest++ > offset) {

			countRequest = 0;
			offset = 600;
			//判断ip地址
			if (strlen(gLocaIp) < 5) {
				getDeviceIp();
				continue;
			}
			//判断配置文件
			if (loadSysCfg == 0) {
				if (SysCfg::getInstance()->load_config(SYSCFG) != 0)
				{
					printf("load syscfg failed.");
					loadSysCfg = 0;
				}
				else {
					loadSysCfg = 1;
				}
				continue;
			}
			//请求数据
			const char *deviceIp = gLocaIp;// SysCfg::getInstance()->get_device_ip().c_str();
			//fwrite("======", 1, strlen("======"), g_fd);// 处理重启逻辑
			//fwrite(deviceIp, 1, strlen(deviceIp), g_fd);// 处理重启逻辑
			//fwrite("======", 1, strlen("======"), g_fd);// 处理重启逻辑

			//fflush(g_fd);
			if (0 != _access(MEMBERCODE_FILE, 0)) {
				//缓存文件不存在
				continue;
			}
			
			int storeId = SysCfg::getInstance()->get_store_id();
			cJSON *json_request = cJSON_CreateObject();

			cJSON_AddStringToObject(json_request, "deviceIp", deviceIp);
			cJSON_AddNumberToObject(json_request, "storeId", storeId);
			//读取membercode
			char memberCode[256] = { 0 };
			FILE *fd = fopen(MEMBERCODE_FILE, "rb");
			if (fd == NULL) {
				continue;
			}
			size_t readSize = fread((void *)&memberCode, 1, sizeof(memberCode), fd);
			
			fclose(fd);

			if (readSize < 3)
			{
				continue;
			}
			cJSON_AddStringToObject(json_request, "memberCode", memberCode);
			const char *out = cJSON_PrintUnformatted(json_request);
			if (out)
			{
				string httpPrefix = "http://";
				string url = httpPrefix + SysCfg::getInstance()->get_host() + CLIENT_CHECK_URL;
				requestControl(url.c_str(), out,strlen(out)+1,10);
				cJSON_free((void *)out);
			}
		}
	}
}

void SideQuestTask() {

	int countRequest = 0;
	int loadSysCfg = 1;
	int offset = 6 * 600; //6分钟后请求第一次

	if (SysCfg::getInstance()->load_config(SYSCFG) != 0)
	{
		printf("load syscfg failed.");
		loadSysCfg = 0;
	}

	while (1) {
		DWORD nPid = 0;
		nPid = getProcessId(L"elixiresports.exe");
		if (nPid == 0) {
			StartProcess(SIDEQUEST_APP);
		}
		Sleep(100);
	}
}
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR    lpCmdLine,
	_In_ int       nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	g_fd = fopen(AMD_GRAPHIC_LOG, "w");
	
	gLocaIp[0] = 0;
	WSADATA wsaData;
	WORD sockVersion = MAKEWORD(2, 2);
	if (::WSAStartup(sockVersion, &wsaData) != 0)
	{
		exit(0);
	}
	getDeviceIp();


	std::thread deamon_app(AppDeamonTask);
	std::thread deamon_sidequest(SideQuestTask);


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
	fclose(g_fd);

	//deamon_app.join();
	//deamon_sidequest.join();

	WSACleanup();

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
		break;
	case WM_QUERYENDSESSION:
		
		break;
		// 其他消息处理...
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}

	return 0;
}