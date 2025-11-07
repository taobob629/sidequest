#include "stdafx.h"
#include "resource2.h"
#include<iostream>
#include<string.h>
#include <windows.h>
#include <shellapi.h>
#pragma comment(lib, "Kernel32.lib")
using namespace std;
#include <tchar.h>
using namespace netfish;


LogOutForm::LogOutForm(const std::wstring& class_name, const std::wstring& theme_directory, const std::wstring& layout_xml)
	: class_name_(class_name)
	, theme_directory_(theme_directory)
	, layout_xml_(layout_xml)
{
	m_wnd_moving = false;
	m_screen_width = GetSystemMetrics(SM_CXSCREEN);
	m_screen_height = GetSystemMetrics(SM_CYSCREEN);
	m_client_width = 480;
	m_client_height = 640;

	m_login_time = GetCurrentTick();

}


LogOutForm::~LogOutForm()
{
}


std::wstring LogOutForm::GetSkinFolder()
{
	return theme_directory_;
}

std::wstring LogOutForm::GetSkinFile()
{
	return layout_xml_;
}

std::wstring LogOutForm::GetWindowClassName() const
{
	return class_name_;
}

std::string LogOutForm::getMemberCode() {

	//std::wstring tmpFile = ui::GlobalManager::GetResourcePath() + L"sidequest\\tmp.txt";
	//std::string strTmpFile = WString2String(tmpFile);

	std::string strTmpFile = SysCfg::getInstance()->get_tmp_dir() + "tmp.txt";

	char szBuff[256] = { 0 };
	string out;
	if (0 == _access(strTmpFile.c_str(), 0))
	{
		FILE *tmpFd = fopen(strTmpFile.c_str(), "rb");
		if (tmpFd)
		{
			fread((void *)&szBuff, 1, sizeof(szBuff), tmpFd);	
			fclose(tmpFd);
			out = szBuff;
			return out;
		}
	}

	return "none";
}

void LogOutForm::InitWindow()
{

	this->SetTaskbarTitle(APP_TITLE_NAME);
	this->SetIcon(IDI_ICON1);
	m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&LogOutForm::OnClicked, this, std::placeholders::_1));
	vbox_cef = dynamic_cast<ui::VBox*>(FindControl(L"vbox_cef"));
	// 从 XML 中查找cef 控件
	cef_control_ = dynamic_cast<nim_comp::CefControlBase*>(FindControl(L"cef_control"));

	cef_control_dev_ = dynamic_cast<nim_comp::CefControlBase*>(FindControl(L"cef_control_dev"));
	//if (!nim_comp::CefManager::GetInstance()->IsEnableOffsetRender())
	cef_control_dev_->SetVisible(false);

	cef_control_->AttachMenuCommand(nbase::Bind(&LogOutForm::OnMenuCommand, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
	cef_control_->AttachTitleChange(nbase::Bind(&LogOutForm::OnTitleChange, this, std::placeholders::_1));
	cef_control_->AttachUrlChange(nbase::Bind(&LogOutForm::OnUrlChange, this, std::placeholders::_1));
	cef_control_->AttachLinkClick(nbase::Bind(&LogOutForm::OnLinkClick, this, std::placeholders::_1));
	cef_control_->AttachBeforeNavigate(nbase::Bind(&LogOutForm::OnBeforeNavigate, this, std::placeholders::_1, std::placeholders::_2));
	cef_control_->AttachLoadingStateChange(nbase::Bind(&LogOutForm::OnLoadingStateChange, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
	cef_control_->AttachLoadStart(nbase::Bind(&LogOutForm::OnLoadStart, this));
	cef_control_->AttachLoadEnd(nbase::Bind(&LogOutForm::OnLoadEnd, this, std::placeholders::_1));
	cef_control_->AttachLoadError(nbase::Bind(&LogOutForm::OnLoadError, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
	cef_control_->AttachDevToolAttachedStateChange(nbase::Bind(&LogOutForm::OnDevToolVisibleChange, this, std::placeholders::_1));
	cef_control_->AttachAfterCreated(nbase::Bind(&LogOutForm::OnAfterCreated, this, std::placeholders::_1));
	cef_control_->AttachBeforeCLose(nbase::Bind(&LogOutForm::OnBeforeClose, this, std::placeholders::_1));
	cef_control_->AttachBeforeContextMenu(nbase::Bind(&LogOutForm::OnBeforeContextMenu, this, std::placeholders::_1, std::placeholders::_2));

	
	char fullUrl[1024];
//	snprintf(fullUrl, sizeof(fullUrl), "%s%s", SysCfg::getInstance()->get_shopping_url().c_str(), BeanAuth::getInstance()->get_login_field().c_str());
	string memberCode = this->getMemberCode();
	snprintf(fullUrl, sizeof(fullUrl), "%s%s", SysCfg::getInstance()->get_logout_url().c_str(), memberCode.c_str());

	cef_control_->LoadURL(fullUrl);
	//QLOG_APP(L"cef request:{0}") << fullUrl;

	cef_control_->SetFocus();

	vbox_cef->SetVisible(true);
}


LRESULT LogOutForm::OnClose(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	PostQuitMessage(0L);

	return __super::OnClose(uMsg, wParam, lParam, bHandled);
}

void LogOutForm::CreateForm(bool hide)
{
	this->Create(GetDesktopWindow(), class_name_.c_str(), WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, 0);

	RECT rect;
	::GetWindowRect(GetHWND(), &rect);
	int w = rect.right - rect.left;
	int h = rect.bottom - rect.top;

	CenterWindow();

	this->ShowWindow();
}

LRESULT LogOutForm::OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	bHandled = FALSE;

	switch (wParam)
	{

	case VK_F12: {
		//退出
#ifdef TEST_MODE
		if (cef_control_->IsAttachedDevTools())
		{
			cef_control_->DettachDevTools();
		}
		else
		{
			cef_control_->AttachDevTools(cef_control_dev_);
		}

		if (nim_comp::CefManager::GetInstance()->IsEnableOffsetRender())
		{
			cef_control_dev_->SetVisible(cef_control_->IsAttachedDevTools());
		}
#endif
		break;
	}
	default:
		break;
	}

	return FALSE;
}

bool LogOutForm::OnClicked(ui::EventArgs* arg)
{
	std::wstring name = arg->pSender->GetName();
	

	return true;
}

LRESULT LogOutForm::OnNcCalcSize(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	return 0;
}

LRESULT LogOutForm::MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if (uMsg == WM_NCCALCSIZE)
	{
		this->OnNcActivate(uMsg, wParam, lParam, bHandled);
		return true;
	}
	else if (uMsg == WM_CLOSE) {
		//bHandled = true;
		return true;
	}
	else if (uMsg == WM_PAINT) {
		bHandled = bHandled;
	}

	return __super::HandleMessage(uMsg, wParam, lParam);
}

void LogOutForm::ScreenToClientEx(POINT &pt)
{
	RECT rt;
	GetWindowRect(m_hWnd, &rt);
	pt.x -= rt.left;
	pt.y -= rt.top;

}

LRESULT LogOutForm::OnLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	bHandled = FALSE;
	POINT point;
	GetCursorPos(&point);
	point_off_ = point;

	RECT rt;
	GetWindowRect(m_hWnd, &rt);
	if (point.x > rt.left && point.y > rt.top && point.x < rt.right && point.y < rt.bottom) {
		m_wnd_moving = true;
	}

	return 0;
}

LRESULT LogOutForm::OnLButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	bHandled = FALSE;
	if (m_wnd_moving)
	{
		m_wnd_moving = false;

		RECT rt;

		GetWindowRect(m_hWnd, &rt);

		Invalidate(rt);
	}
	return 0;
}

LRESULT LogOutForm::OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	return 0;

	bHandled = FALSE;

	if (m_wnd_moving)
	{
		RECT rt;
		POINT point;
		int offset_x;
		int offset_y;
		GetCursorPos(&point);
		if (point.x == point_off_.x && point.y == point_off_.y)
		{
			return 0;
		}
		offset_x = point.x - point_off_.x;
		offset_y = point.y - point_off_.y;
		GetWindowRect(m_hWnd, &rt);

		if ((rt.left + offset_x > 0) &&
			((rt.left + offset_x) < (m_screen_width - m_client_width)) &&
			((rt.top + offset_y) > 0) &&
			((rt.top + offset_y) < (m_screen_height - m_client_height))) {
			MoveWindow(GetHWND(), rt.left + offset_x, rt.top + offset_y, m_client_width, m_client_height, FALSE);
		}

		point_off_ = point;
		bHandled = TRUE;
	}

	return 0;
}

LRESULT LogOutForm::OnNcHitTest(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	POINT point;
	GetCursorPos(&point);
	point_off_ = point;
	ScreenToClientEx(point);

	if (point.x > 0 && point.y > 0)
	{
		return HTCLIENT;
	}
	else {
		return WindowImplBase::OnNcHitTest(uMsg, wParam, lParam, bHandled);
	}
}


ui::Control* LogOutForm::CreateControl(const std::wstring& pstrClass)
{
	// 扫描 XML 发现有名称为 CefControl 的节点，则创建一个 ui::CefControl 控件
	if (pstrClass == L"CefControl")
	{
		if (nim_comp::CefManager::GetInstance()->IsEnableOffsetRender())
			return new nim_comp::CefControl;
		else
			return new nim_comp::CefNativeControl;
	}

	return NULL;
}

void LogOutForm::OnLoadEnd(int httpStatusCode)
{
	/*FindControl(L"btn_back")->SetEnabled(cef_control_->CanGoBack());
	FindControl(L"btn_forward")->SetEnabled(cef_control_->CanGoForward());*/

	// 注册一个方法提供前端调用
	/*cef_control_->RegisterCppFunc(L"ShowMessageBox", ToWeakCallback([this](const std::string& params, nim_comp::ReportResultFunction callback) {
	nim_comp::Toast::ShowToast(nbase::UTF8ToUTF16(params), 3000, GetHWND());
	callback(false, R"({ "message": "Success." })");
	}));*/
	//StartTimerTask();
}

void LogOutForm::OnBeforeContextMenu(CefRefPtr<CefContextMenuParams> params, CefRefPtr<CefMenuModel> model)
{
	model->Clear();
}

//未用该函数
void LogOutForm::CppOpenFileCall(const std::string&params, nim_comp::ReportResultFunction callback)
{
	HINSTANCE hInst = ShellExecute(NULL, (LPCWSTR)"open", (LPCWSTR)params.data(), NULL, NULL, SW_SHOWNORMAL);
	if ((DWORD)hInst < 32)
	{
		if (callback)
		{
			std::string str_ = "open " + params + " fail.";
			callback(false, R"({"message": "open file fail"})");
		}
	}
}
LPWSTR STDString2LPCWCHEX(const std::string strcs)
{
	UINT len = MultiByteToWideChar(CP_ACP, 0, strcs.c_str(), -1, NULL, 0);
	LPWSTR  wszasc = new WCHAR[len + 1];
	MultiByteToWideChar(CP_ACP, 0, strcs.c_str(), -1, wszasc, len);
	return wszasc;
}
std::string ws2sEX(const std::wstring& ws)
{
	int len;
	int slen = (int)ws.length() + 1;
	len = WideCharToMultiByte(CP_ACP, 0, ws.c_str(), slen, NULL, 0, NULL, NULL);
	char* buf = new char[len];
	WideCharToMultiByte(CP_ACP, 0, ws.c_str(), slen, buf, len, NULL, NULL);
	std::string r(buf);
	delete[] buf;
	return r;
}
int LogOutForm::CppFunctionCall(const std::string&params, nim_comp::ReportResultFunction callback)
{
	Json::Value values;
	Json::Reader reader;
	if (reader.parse(params.c_str(), values))
	{
		if (values.isMember("cmd"))
		{
			std::wstring cmd = nbase::UTF8ToUTF16(values["cmd"].asString());
			if (cmd == L"lockpc")
			{
				if (values["password"].asString().length() <= 0) return 1;

				std::wstring pswd = nbase::UTF8ToUTF16(values["password"].asString());
				SysCfg::getInstance()->set_lock_pwd(WString2String(pswd));
				LockForm::ShowCustomWindow(L"lockform", L"sidequest", L"lockform.xml");
				return 1;
			}
			else if (cmd == L"exec") {

				std::wstring temp = nbase::UTF8ToUTF16(values["password"].asString());
				std::string path = ws2sEX(temp);
				SHELLEXECUTEINFO  ShExecInfo = { 0 };
				ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
				ShExecInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
				ShExecInfo.hwnd = NULL;
				ShExecInfo.lpVerb = NULL;
				ShExecInfo.lpFile = string2LPCWSTREX(path);
				//ShExecInfo.lpFile = L"D:\\Dbgview\\Dbgview.exe"; // 预执行程序
				//ShExecInfo.lpParameters = STDString2LPCWCH(command); // 参数
				ShExecInfo.lpDirectory = NULL;
				ShExecInfo.nShow = SW_SHOWMINIMIZED; // 隐藏执行
				ShExecInfo.hInstApp = NULL;
				BOOL flag = ShellExecuteEx(&ShExecInfo);
				if (flag) {
					this->ShowWindow(false);
					return 1;
				}
				else
					return 0;
				// 等待
				//WaitForSingleObject(ShExecInfo.hProcess, INFINITE);

			}
			else if (cmd == L"http") {
				std::wstring temp = nbase::UTF8ToUTF16(values["password"].asString());
				std::string path = ws2sEX(temp);
				ShellExecute(NULL, L"open", string2LPCWSTREX(path), NULL, NULL, SW_SHOWNORMAL);
				this->ShowWindow(false);


				// 等待
				//WaitForSingleObject(ShExecInfo.hProcess, INFINITE);

			}
			else if (cmd == L"signout")
			{
#if 0
				StdClosure cb = [=]() {
					int errCode = 0;
					Json::Value root;

					root["memberCode"] = BeanAuth::getInstance()->get_member_code();
					root["memberId"] = BeanAuth::getInstance()->get_member_id();
					root["storeId"] = std::to_string(SysCfg::getInstance()->get_store_id());
					root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
					string param = root.toStyledString();
					string out = SdkCall::getInstance()->checkout(param, &errCode);

					if (errCode == 0) {
						Json::Reader reader;
						Json::Value  root;
						if (reader.parse(out, root)) {
							int code = root["code"].asInt();
							if (code == 200) {
#ifdef TEST_MODE 
								JumpToLoginForm();
#else
								ShutDown(PC_PowerOff);
								//ShutDownEx(PC_PowerOff);

#endif
							}
							else {
								sidequest::Toast::ShowToast(StringToWString(root["msg"].asString()), 3000, GetHWND());
							}
						}
					}
					else {
						sidequest::Toast::ShowToast(L"access server exception", 3000, GetHWND());
					}
				};
				Post2UI(cb);
#else

				//单独的结算应用

				StdClosure cb = [=]() {
					int errCode = 0;
					Json::Value root;

					root["memberCode"] = BeanAuth::getInstance()->get_member_code();
					root["memberId"] = BeanAuth::getInstance()->get_member_id();
					root["storeId"] = std::to_string(SysCfg::getInstance()->get_store_id());
					root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
					string param = root.toStyledString();
					SdkCall::getInstance()->checkout(param, &errCode);



				
#ifdef TEST_MODE 
					sidequest::Toast::ShowToast(L"执行关机......", 3000, GetHWND());
#else
					ShutDown(PC_PowerOff);
#endif
				};
				Post2UI(cb);
#endif


				return 1;

			}
			else if (cmd == L"signout_app")
			{
				//单独的结算应用

				StdClosure cb = [=]() {
					int errCode = 0;
					Json::Value root;

					std::wstring temp = nbase::UTF8ToUTF16(values["memberCode"].asString());
					std::string memberCode = ws2sEX(temp);
					temp = nbase::UTF8ToUTF16(values["memberId"].asString());
					std::string memberId = ws2sEX(temp);
					int storeId = values["storeId"].asInt();
					temp = nbase::UTF8ToUTF16(values["deviceIp"].asString());
					std::string deviceIp = ws2sEX(temp);

					root["memberCode"] = memberCode;// BeanAuth::getInstance()->get_member_code();
					root["memberId"] = memberId;// BeanAuth::getInstance()->get_member_id();
					root["storeId"] = storeId;// std::to_string(SysCfg::getInstance()->get_store_id());
					root["deviceIp"] = deviceIp;// SysCfg::getInstance()->get_device_ip();
					string param = root.toStyledString();
					SdkCall::getInstance()->checkout(param, &errCode);


#ifdef TEST_MODE 
					sidequest::Toast::ShowToast(L"执行关机......", 3000, GetHWND());
#else
					ShutDown(PC_PowerOff);
#endif
				};
				Post2UI(cb);

				return 1;

			}
			else if (cmd == L"close")
			{
				this->Close();
			}
			if (callback)
				callback(false, R"({"message": "Call C++ function successfully."})");

		}
	}
	return 0;
}
LPCWSTR LogOutForm::string2LPCWSTREX(std::string stdstr) {

	size_t strsize = stdstr.length() + 1;
	size_t convertedChars = 0;
	wchar_t *wcstring = (wchar_t *)malloc(sizeof(wchar_t)*(stdstr.length() - 1));
	mbstowcs_s(&convertedChars, wcstring, strsize, stdstr.c_str(), _TRUNCATE);
	return wcstring;
}

void LogOutForm::ShowMessage(const std::string&params, nim_comp::ReportResultFunction callback)
{
	Json::Value values;
	Json::Reader reader;
	if (reader.parse(params.c_str(), values))
	{
		if (values.isMember("message"))
		{
			std::wstring message = nbase::UTF8ToUTF16(values["message"].asString());
			std::wstring content = nbase::StringPrintf(L"Received Msg From JS: %s", message.c_str());
			ShowMsgBox(GetHWND(), MsgboxCallback(), content, false, L"test", false);

			if (callback)
				callback(false, R"({"message": "Call C++ function successfully."})");
		}
	}
}

bool LogOutForm::OnMenuCommand(CefRefPtr<CefContextMenuParams> params, int command_id, CefContextMenuHandler::EventFlags event_flags)
{
	return false;
}

void LogOutForm::OnTitleChange(const std::wstring& title)
{}
void LogOutForm::OnUrlChange(const std::wstring& url)
{}
bool LogOutForm::OnLinkClick(const std::wstring& url)
{
	return true;

}
CefRequestHandler::ReturnValue LogOutForm::OnBeforeNavigate(CefRefPtr<CefRequest> request, bool is_redirect)
{
	return RV_CONTINUE;
}
void LogOutForm::OnLoadingStateChange(bool isLoading, bool canGoBack, bool canGoForward)
{}
void LogOutForm::OnLoadStart()
{}

void LogOutForm::OnLoadError(CefLoadHandler::ErrorCode errorCode, const CefString& errorText, const CefString& failedUrl)
{
}
void LogOutForm::OnAfterCreated(CefRefPtr<CefBrowser> browser)
{
	cef_control_->RegisterCppFunc(L"showCppMessage2", nbase::Bind(&LogOutForm::ShowMessage, this, std::placeholders::_1, std::placeholders::_2));

	cef_control_->RegisterCppFunc(L"cppFunctionInvoke", nbase::Bind(&LogOutForm::CppFunctionCall, this, std::placeholders::_1, std::placeholders::_2));

}
void LogOutForm::OnBeforeClose(CefRefPtr<CefBrowser> browser)
{}

void LogOutForm::ShowDevView()
{}
void LogOutForm::OnDevToolVisibleChange(bool visible)
{}