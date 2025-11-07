
#include "stdafx.h"
//#include "main.h"
//#include "fileutils.h"

#pragma comment(lib,"ws2_32.lib")

using namespace netfish;

SdkCall* SdkCall::m_instance = NULL;
BeanAuth *BeanAuth::m_instance = NULL;
SysCfg *SysCfg::m_instance = NULL;

HINSTANCE ghInstance;
static int gJoinMode = 0;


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
DWORD GetExistSideQuestPid(LPCTSTR lpProcessName,int pid)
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
			if (dwRet == pid)
			{
				dwRet = 0;
				continue;
			}
			else
			{
				break;
			}
		}
	} while (::Process32Next(hSnapShot, &pe32));
	::CloseHandle(hSnapShot);
	return dwRet;
}

ui::Control* MyCreateControlCallback(const std::wstring& sName)
{
	if (sName == L"VirtualTileBox")
	{
		return new VirtualTileBox();
	}
	return nullptr;
}


bool RestartApp()
{
	/*std::wstring tmpFile = ui::GlobalManager::GetResourcePath() + L"sidequest\\tmp.txt";
	std::string strTmpFile = WString2String(tmpFile);*/

	std::string strTmpFile = SysCfg::getInstance()->get_tmp_dir() + "tmp.txt";
	
	if (0 == _access(strTmpFile.c_str(), 0)) 
	{
		FILE *tmpFd = fopen(strTmpFile.c_str(), "rb");
		if (tmpFd)
		{
			char szBuff[256] = { 0 };
			size_t readSize = fread((void *)&szBuff, 1, sizeof(szBuff), tmpFd);
			if (readSize < 3)
			{
				return false;
			}
			fclose(tmpFd);
			//调用接口
			int errCode = 0;
			Json::Value root;
			root["memberCode"] = szBuff;

			std::string param = root.toStyledString();
			std::string out = netfish::SdkCall::getInstance()->reflush(param, &errCode);
			if (errCode == 0)
			{
				if (BeanAuth::getInstance()->build(out) == 0)
				{
					if ((BeanAuth::getInstance()->get_retcode() == 200) || (BeanAuth::getInstance()->get_retcode() == 10))
					{
						if (BeanAuth::getInstance()->get_member_login_status() == 1)
						{
							//跳转到mainform
							MainForm *mainform = new MainForm(L"SideQuest", L"sidequest", L"mainform.xml");
							if (gJoinMode == 1) 
							{
								//桌面双击的情况
								mainform->CreateForm(false);
							}
							else 
							{
								mainform->CreateForm(true);
							}
							return true;
						}
					}
				}
			}
		}
	}
	return false;
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR    lpCmdLine,
	_In_ int       nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);


	//初始化socket环境
	WSADATA wsaData;
	WORD sockVersion = MAKEWORD(2, 2);
	if (::WSAStartup(sockVersion, &wsaData) != 0)
	{
		exit(0);
	}
#ifndef LOGOUT
	//查看应用是否已经启动过
	int pid = getpid();
	DWORD exist_pid = GetExistSideQuestPid(L"elixiresports.exe", pid);
	if (exist_pid != 0)
	{
		char szParam[256] = { 0 };
		_snprintf(szParam, sizeof(szParam), "/F /PID %d /T", exist_pid);
		ShellExecuteA(NULL, "open", "taskkill.exe", szParam, NULL, SW_HIDE);

		gJoinMode = 1;
	}

#endif
	HICON hIcon = ::LoadIcon(hInstance, L"IDI_ICON1");


	nim_comp::CefManager::GetInstance()->AddCefDllToPath();

	HRESULT hr = ::OleInitialize(NULL);
	if (FAILED(hr))
		return 0;
	// 初始化 CEF

	if (CreateCacheDir() == false) {
		return 0;
	}


	ghInstance = hInstance;

	wstring szPath = GetCacheDir();

	CefSettings settings;

#ifdef TEST_MODE
	if (!nim_comp::CefManager::GetInstance()->Initialize(nbase::win32::GetCurrentModuleDirectory() + L"cef_temp\\", settings, kEnableOffsetRender))
	{
		return 0;
	}
#else
	/*if (!nim_comp::CefManager::GetInstance()->Initialize(szPath + L"\\cef_temp\\", settings, kEnableOffsetRender))
	{
		return 0;
	}*/
	if (!nim_comp::CefManager::GetInstance()->Initialize(nbase::win32::GetCurrentModuleDirectory() + L"cef_temp\\", settings, kEnableOffsetRender))
	{
		return 0;
	}
#endif
	//wstring moduleFileName;
	//Hydr10n::FileUtils::GetModuleFileNameW(moduleFileName);	

	// 创建主线程
	MainThread thread;

	// 执行主线程循环
	thread.RunOnCurrentThreadWithLoop(nbase::MessageLoop::kUIMessageLoop);

	// 清理 CEF
	nim_comp::CefManager::GetInstance()->UnInitialize();

	::OleUninitialize();


	return 0;

}

void MainThread::Init()
{
	nbase::ThreadManager::RegisterThread(kThreadUI);
	PreMessageLoop();

	// 获取资源路径，初始化全局参数
	// 默认皮肤使用 resources\\themes\\default
	// 默认语言使用 resources\\lang\\zh_CN
	// 如需修改请指定 Startup 最后两个参数
#ifdef TEST_MODE
	std::wstring theme_dir = nbase::win32::GetCurrentModuleDirectory();
#else
	//std::wstring theme_dir = GetAppSpecialResourcePath();// nbase::win32::GetCurrentModuleDirectory();
	std::wstring theme_dir = nbase::win32::GetCurrentModuleDirectory();

#endif
	ui::GlobalManager::Startup(theme_dir + L"resources\\", MyCreateControlCallback, false);
	//设置日志等级
#ifdef TEST_MODE
	QLogImpl::GetInstance()->SetLogFile(ui::GlobalManager::GetResourcePath() + L"sidequest\\log.txt");
#else
	//QLogImpl::GetInstance()->SetLogFile(GetCacheDir() + L"\\log.txt");
	QLogImpl::GetInstance()->SetLogFile(ui::GlobalManager::GetResourcePath() + L"sidequest\\log.txt");

#endif
	QLogImpl::GetInstance()->SetLogLevel(LV_PRO);

	//读取配置文件
	//std::wstring cfgPath = ui::GlobalManager::GetResourcePath() + L"netfish\\cfg\\appcfg.xml";
	std::wstring cfgPath = ui::GlobalManager::GetResourcePath() + L"sidequest\\appcfg.xml";

	if(SysCfg::getInstance()->load_config(WString2String(cfgPath)) != 0)
	{
		nim_comp::Toast::ShowToast(L"load config failed..", 5000, GetDesktopWindow());
	}

	char host_name[128];
	std::string ip_address;
	if (gethostname(host_name, 128) == 0)
	{
		struct hostent *host;
		host = gethostbyname(host_name);
		for (int i = 0; host != NULL && host->h_addr_list[i] != NULL; ++i)
		{
			char *ip = ::inet_ntoa(*(struct in_addr*)host->h_addr_list[i]);
			if (ip)
			{
				ip_address.assign(ip, strlen(ip));
				if (ip_address.find(SysCfg::getInstance()->get_net_prefix()) != ip_address.npos) {
					//就是这个地址
					SysCfg::getInstance()->set_device_ip(ip_address);
					SysCfg::getInstance()->has_deviceip_flag();
					QLOG_ERR(L"ip:{0}") << ip_address;
					break;
				}
			}
		}
	}
#ifdef LOGOUT
	LogOutForm *form = new LogOutForm(L"logoutForm", L"sidequest", L"LogOutForm.xml");
	form->CreateForm(false);
#else
	//这里要判断是否崩溃重启，如果是崩溃或某种啥进程后重启应用，检测本地存储的token文件是否存在，如果存在，读取token信息进行登录
	if (0)
	{
		MainForm *mainform = new MainForm(L"SideQuest", L"sidequest", L"mainform.xml");
		mainform->CreateForm(true);
	}
	else
	{
		if (RestartApp() == false)
		{
			LoginForm*          m_LoginForm;
			m_LoginForm = new LoginForm(L"login", L"sidequest", L"loginform.xml");
			m_LoginForm->CreateForm();
		}
	}

#endif // LOGOUT

	nbase::ThreadManager::RegisterThread(kThreadUI);
}

void MainThread::Cleanup()
{
	ui::GlobalManager::Shutdown();
	SetThreadWasQuitProperly(true);
	nbase::ThreadManager::UnregisterThread();
}

void MainThread::PreMessageLoop()
{
	login_thread_.reset(new LoginThread(KThreadLogin, "Login Thread"));
	login_thread_->Start();
	heart_thread_.reset(new HeartThread(kThreadHeart, "Heart Thread"));
	heart_thread_->Start();
	proc_thread_.reset(new ProcThread(kThreadProc, "Proc Thread"));
	proc_thread_->Start();
	advert_thread_.reset(new AdvertThread(kThreadAdvert, "Advert Thread"));
	advert_thread_->Start();
}

void MainThread::PostMessageLoop()
{
	login_thread_->Stop();
	login_thread_.reset(NULL);
	heart_thread_->Stop();
	heart_thread_.reset(NULL);
	proc_thread_->Stop();
	proc_thread_.reset(NULL);
	advert_thread_->Stop();
	advert_thread_.reset(NULL);
}
