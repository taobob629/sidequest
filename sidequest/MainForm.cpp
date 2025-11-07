#include "stdafx.h"
#include "resource2.h"
#include "RewardProvider.h"
#include<iostream>
#include<string.h>
#include <windows.h>
#include <shellapi.h>
#pragma comment(lib, "Kernel32.lib")
using namespace std;
#include <tchar.h>
using namespace netfish;


MainForm::MainForm(const std::wstring& class_name, const std::wstring& theme_directory, const std::wstring& layout_xml)
	: class_name_(class_name)
	, theme_directory_(theme_directory)
	, layout_xml_(layout_xml)
{
	m_sec_count = 0;

	m_force_heartbeat = true;

	m_failure_count = 0;
	m_heart_duration = 60 * 1000;
	m_heart_failure_threshold = 5;


	m_advert_duration = 5 * 1000; // 间隔5秒切换一次

	m_advert_play_index = 0;

	m_logout_flag = false;

	m_wnd_moving = false;
	m_screen_width = GetSystemMetrics(SM_CXSCREEN);
	m_screen_height = GetSystemMetrics(SM_CYSCREEN);
	m_client_width = 1600;
	m_client_height = 900;

	m_login_time = GetCurrentTick();

	m_proc_duration = SysCfg::getInstance()->get_procreport_interval();
	if (m_proc_duration == 0)
	{
		m_proc_duration = 15 * 60 * 1000;
	}

	m_play_300_done = false;
	m_play_600_done = false;
	m_play_900_done = false;
	m_play_1800_done = false;

}


MainForm::~MainForm()
{
}


std::wstring MainForm::GetSkinFolder()
{
	return theme_directory_;
}

std::wstring MainForm::GetSkinFile()
{
	return layout_xml_;
}

std::wstring MainForm::GetWindowClassName() const
{
	return class_name_;
}

void MainForm::InitWindow()
{
	//提示是否需要重设密码

	this->SetTaskbarTitle(APP_TITLE_NAME);
	this->SetIcon(IDI_ICON1);
	m_TrayIcon.CreateTrayIcon(this->GetHWND(), IDI_ICON1, APP_TITLE_NAME, WM_TRAYICON_NOTIFY);

	m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&MainForm::OnClicked, this, std::placeholders::_1));
	vbox_cef = dynamic_cast<ui::VBox*>(FindControl(L"vbox_cef"));
	// 从 XML 中查找cef 控件
	cef_control_ = dynamic_cast<nim_comp::CefControlBase*>(FindControl(L"cef_control"));

	cef_control_dev_ = dynamic_cast<nim_comp::CefControlBase*>(FindControl(L"cef_control_dev"));
	//if (!nim_comp::CefManager::GetInstance()->IsEnableOffsetRender())
		cef_control_dev_->SetVisible(false);

	cef_control_->AttachMenuCommand(nbase::Bind(&MainForm::OnMenuCommand, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
	cef_control_->AttachTitleChange(nbase::Bind(&MainForm::OnTitleChange, this, std::placeholders::_1));
	cef_control_->AttachUrlChange(nbase::Bind(&MainForm::OnUrlChange, this, std::placeholders::_1));
	cef_control_->AttachLinkClick(nbase::Bind(&MainForm::OnLinkClick, this, std::placeholders::_1));
	cef_control_->AttachBeforeNavigate(nbase::Bind(&MainForm::OnBeforeNavigate, this, std::placeholders::_1, std::placeholders::_2));
	cef_control_->AttachLoadingStateChange(nbase::Bind(&MainForm::OnLoadingStateChange, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
	cef_control_->AttachLoadStart(nbase::Bind(&MainForm::OnLoadStart, this));
	cef_control_->AttachLoadEnd(nbase::Bind(&MainForm::OnLoadEnd, this, std::placeholders::_1));
	cef_control_->AttachLoadError(nbase::Bind(&MainForm::OnLoadError, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
	cef_control_->AttachDevToolAttachedStateChange(nbase::Bind(&MainForm::OnDevToolVisibleChange, this, std::placeholders::_1));
	cef_control_->AttachAfterCreated(nbase::Bind(&MainForm::OnAfterCreated, this, std::placeholders::_1));
	cef_control_->AttachBeforeCLose(nbase::Bind(&MainForm::OnBeforeClose, this, std::placeholders::_1));
	cef_control_->AttachBeforeContextMenu(nbase::Bind(&MainForm::OnBeforeContextMenu, this, std::placeholders::_1, std::placeholders::_2));

	/*char paramData[256];
	snprintf(paramData, sizeof(paramData),
		"%s?data={\"store_id\":%d,\"memberCode\":\"%s\",\"deviceIp\":\"%s\",\"memberId\":\"%s\",\"authCode\":\"%s\",\"appointmentMsg\":\"%s\",\"balance\":\"%.2f\"}", SysCfg::getInstance()->get_shopping_url().c_str(), atoi(BeanAuth::getInstance()->get_store_id().c_str()),
		BeanAuth::getInstance()->get_member_code().c_str(), SysCfg::getInstance()->get_device_ip().c_str(), BeanAuth::getInstance()->get_member_id().c_str(),
		BeanAuth::getInstance()->get_auth_code().c_str(),SysCfg::getInstance()->get_book_name().c_str(),BeanAuth::getInstance()->get_member_balance());
	
	QLOG_APP(L"cef request:{0}") << paramData;*/

	char fullUrl[1024];
	snprintf(fullUrl, sizeof(fullUrl), "%s?data=%s", SysCfg::getInstance()->get_shopping_url().c_str(), BeanAuth::getInstance()->get_login_field().c_str());

	cef_control_->LoadURL(fullUrl);
	//QLOG_APP(L"cef request:{0}") << fullUrl;

	cef_control_->SetFocus();

	if (BeanAuth::getInstance()->get_admin() != 1)
	{
		StartTimerTask();
	}

	vbox_cef->SetVisible(true);

	if (0)
	{
		int newPasswdShow = SysCfg::getInstance()->get_new_passwd_box_flag();
		if (newPasswdShow == 1) {
			netfish::NewPasswdBoxShow(GetHWND(),
				StringToWString(BeanAuth::getInstance()->get_member_code()),
				L"please reset your password!");
		}
	}
}

void MainForm::StartTimerTask()
{
	one_second_timer.Cancel();
	StdClosure task = nbase::Bind(&MainForm::OneSecondTimer, this);
	nbase::ThreadManager::PostRepeatedTask(kThreadHeart, one_second_timer.ToWeakCallback(task), nbase::TimeDelta::FromMilliseconds(1000));

	/*one_millisecond_timer.Cancel();
	task = nbase::Bind(&MainForm::OneMillisecondTimer, this);
	nbase::ThreadManager::PostRepeatedTask(kThreadHeart, one_millisecond_timer.ToWeakCallback(task), nbase::TimeDelta::FromMilliseconds(100));*/
}

LRESULT MainForm::OnClose(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	//PostQuitMessage(0L);
	if ((uMsg == WM_CLOSE) && (m_logout_flag == false)) {
		bHandled = true;
		return bHandled;
	}

	return __super::OnClose(uMsg, wParam, lParam, bHandled);
}

void MainForm::CreateForm(bool hide)
{
	this->Create(GetDesktopWindow(), class_name_.c_str(), WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, 0);

	RECT rect;
	::GetWindowRect(GetHWND(), &rect);
	int w = rect.right - rect.left;
	int h = rect.bottom - rect.top;

	CenterWindow();
	this->ShowWindow();


	//::SetWindowPos(m_hWnd, HWND_BOTTOM, 35, 42, 1885, 1007, SWP_NOACTIVATE);

	SetWindowLong(this->GetHWND(), GWL_STYLE, WS_VISIBLE | WS_CHILD | WS_POPUP);
	SetWindowPos(this->GetHWND(), NULL, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), SWP_SHOWWINDOW);
	
	if (hide)
	{
		m_hide = hide;
		this->ShowWindow(false);
	}
}

void MainForm::OnCheckOut(checkout::MsgBoxRet ret)
{
	if (ret == checkout::MsgBoxRet::MB_YES) {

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
						//JumpToLoginForm();
						Json::Value LogBody;
						int errCode = 0;

						LogBody["memberCode"] = BeanAuth::getInstance()->get_member_code();
						LogBody["content"] = out;
						LogBody["reason"] = "user OnCheckOut [114]";

						LogBody["storeId"] = std::to_string(SysCfg::getInstance()->get_store_id());
						LogBody["deviceIp"] = SysCfg::getInstance()->get_device_ip();
						string param = LogBody.toStyledString();
						SdkCall::getInstance()->checkOutLog(param, &errCode);


						ShutDown(PC_PowerOff);
						//ShutDownEx(PC_PowerOff);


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
	}

}

void MainForm::OnTopUp()
{
	m_force_heartbeat = true;
}

LRESULT MainForm::OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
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

bool MainForm::OnClicked(ui::EventArgs* arg)
{
	std::wstring name = arg->pSender->GetName();
	if (name == L"btn_lock_pc") {
		//LockWorkStation(); //系统锁屏方法
		netfish::ShowLockPwdBox(GetHWND(), [](netfish::PwdBoxRet ret, wstring& pwd) {
			if (ret == netfish::PwdBoxRet::MB_YES) {
				//记录密码
				SysCfg::getInstance()->set_lock_pwd(WString2String(pwd));
				LockScreen::ShowCustomWindow(L"lockscreen", L"netfish", L"lockscreen.xml");
			}
		}, L"check out", false, L"lock pc", false);

	}
	else if (name == L"btn_check_out") {
		wstring tax = nbase::StringPrintf(L"%.2f", BeanAuth::getInstance()->get_member_consume() / (6 * 100.0));
		wstring subtotal = nbase::StringPrintf(L"%.2f", BeanAuth::getInstance()->get_member_consume() / 100.0 - BeanAuth::getInstance()->get_member_consume() / (6 * 100.0));
		wstring totalprice = nbase::StringPrintf(L"%.2f", BeanAuth::getInstance()->get_member_consume() / 100.0);
		wstring starttime = GetTimeByTick(atol(BeanAuth::getInstance()->get_member_login_time().c_str()));
		wstring endtime = GetTimeByTick(GetCurrentTick());
		wstring servicelength = nbase::StringPrintf(L"%dMins", (GetCurrentTick() - atoi(BeanAuth::getInstance()->get_member_login_time().c_str())) / 60);
		wstring balance = nbase::StringPrintf(L"%.2f", BeanAuth::getInstance()->get_member_balance() / 100.0);
		wstring accountno = StringToWString(BeanAuth::getInstance()->get_member_code());
	}
	else if (name == L"btn_pack_night") {
		nim_comp::ShowMsgBox(GetHWND(), nim_comp::MsgboxCallback(), L"pack night", false, L"测试", false);
	}
	else if (name == L"btn_top_up") {
		netfish::TopUpCallback cb = nbase::Bind(&MainForm::OnTopUp, this);
		cb = ToWeakCallback(cb);

		netfish::ShowTopUpBox(GetHWND(), cb, L"top up", false, L"top up", false);
	}
	else if (name == L"btn_shopping") {
		if (vbox_cef->IsVisible()) {
			vbox_cef->SetVisible(false);
		}
		else {
			vbox_cef->SetVisible(true);
			cef_control_->Refresh();
		}

	}
	else if (name == L"btn_wangyoo_app_download") {
		//netfish::ShowSideQuestDownloadBox(GetHWND(), L"sidequest download", false);
		std::string text = "c++ call js function";
		Json::Value values;
		values["message"] = text;
		cef_control_->CallJSFunction(L"showJsMessage", nbase::UTF8ToUTF16(values.toStyledString()), ToWeakCallback([this](const std::string& json_result) {
			Json::Value values;
			Json::Reader reader;
			if (reader.parse(json_result, values))
			{
				std::wstring message = nbase::UTF8ToUTF16(values["message"].asString());
				ShowMsgBox(GetHWND(), MsgboxCallback(), message.c_str(), false);
			}
		}));
	}
	else if (name == L"btn_wangyoo_index") {
		wstring index = StringToWString(SysCfg::getInstance()->get_sidequest_index());
		ShellExecute(NULL, L"open", index.c_str(), NULL, NULL, SW_SHOWNORMAL);
	}

	return true;
}

LRESULT MainForm::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (uMsg == WM_TRAYICON_NOTIFY)
	{
		if (lParam == WM_LBUTTONDBLCLK)
		{
			this->ActiveWindow();
			this->ShowWindow(true);

			ui::UiRect rect;
			rect.left = 0;
			rect.right = GetSystemMetrics(SM_CXSCREEN);
			rect.top = 0;
			rect.bottom = GetSystemMetrics(SM_CYSCREEN);
			this->Invalidate(rect);
		}
		else if (lParam == WM_RBUTTONUP)
		{
			//右键不允许退出
			return true;
			POINT pt; GetCursorPos(&pt);
			//右击后点别地可以清除“右击出来的菜单”
			SetForegroundWindow(m_hWnd);
			//托盘菜单    win32程序使用的是HMENU，如果是MFC程序可以使用CMenu
			HMENU hMenu;
			//生成托盘菜单
			hMenu = CreatePopupMenu();
			//添加菜单,关键在于设置的一个标识符  WM_ONCLOSE 点击后会用到
			AppendMenu(hMenu, MF_STRING, WM_TRAYICON_CLOSE, _T("退出程序"));
			//弹出菜单,并把用户所选菜单项的标识符返回
			int cmd = TrackPopupMenu(hMenu, TPM_RETURNCMD, pt.x, pt.y, NULL, m_hWnd, NULL);
			//如果标识符是WM_ONCLOSE则关闭
			if (cmd == WM_TRAYICON_CLOSE)
			{
				//退出程序
				this->Close(0);
			}
		}

		return TRUE;
	}

	return __super::HandleMessage(uMsg, wParam, lParam);
}

LRESULT MainForm::OnNcCalcSize(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	return 0;
}

LRESULT MainForm::MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if (uMsg == WM_NCCALCSIZE)
	{
		this->OnNcActivate(uMsg, wParam, lParam, bHandled);
		return true;
	}
	else if (uMsg == WM_CLOSE) {
		bHandled = true;
		return true;
	}
	else if (uMsg == WM_PAINT) {
		bHandled = bHandled;
	}

	return __super::HandleMessage(uMsg, wParam, lParam);
}

void MainForm::ScreenToClientEx(POINT &pt)
{
	RECT rt;
	GetWindowRect(m_hWnd, &rt);
	pt.x -= rt.left;
	pt.y -= rt.top;

}

LRESULT MainForm::OnLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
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

LRESULT MainForm::OnLButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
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

LRESULT MainForm::OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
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

LRESULT MainForm::OnNcHitTest(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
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

std::string MainForm::BuildHeartBeatParam()
{
	long onlineTime;
	int maxLevel = -1;

	vector<netfish::TaskInfo *> destVecTask = BeanAuth::getInstance()->get_task_vec();

	Json::Value root;
	Json::Value onlineTskObj;

	root["memberId"] = BeanAuth::getInstance()->get_member_id();
	root["memberCode"] = BeanAuth::getInstance()->get_member_code();
	root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
	root["storeId"] = BeanAuth::getInstance()->get_store_id();
	root["first"] = m_force_heartbeat;

	onlineTime = GetCurrentTick() - m_login_time;

	for (auto pos = destVecTask.begin(); pos != destVecTask.end(); ++pos) {
		if ((*pos)->id == Type_SJ) {
			//上机任务
			if (onlineTime >= (*pos)->threshold) {
				maxLevel = (*pos)->level;
			}
		}
	}

	if (maxLevel != -1) {
		//上机有奖励
		for (auto pos = destVecTask.begin(); pos != destVecTask.end(); ++pos) {
			if (((*pos)->id == 1) && ((*pos)->level == maxLevel)) {
				onlineTskObj["id"] = (*pos)->id;
				onlineTskObj["name"] = (*pos)->name;
				onlineTskObj["description"] = (*pos)->description;
				onlineTskObj["url"] = (*pos)->url;
				onlineTskObj["url2"] = (*pos)->url2;
				onlineTskObj["type"] = (*pos)->type;
				onlineTskObj["threshold"] = (*pos)->threshold;
				onlineTskObj["level"] = (*pos)->level;
				onlineTskObj["couponId"] = (*pos)->couponid;
				break;
			}
		}
	}

	root["onLineTask"] = onlineTskObj;

	return root.toStyledString();
}

void MainForm::UpdateMemberInfo(float balance, int free_duration)
{
	char balance_str[21];
	//snprintf(balance_str, sizeof(balance_str), "$%.2f", balance/100.0);
	snprintf(balance_str, sizeof(balance_str), "%.2f", balance / 100.0);

	//lab_account_balance->SetText(StringToWString(balance_str));
	BeanAuth::getInstance()->set_member_balance(balance);

	int freeHour = free_duration / 3600;
	int freeMin = (free_duration % 3600) / 60;
	//lab_free_time->SetText(StringToWString(std::to_string(freeHour) + "h" + std::to_string(freeMin) + "m"));

	//long online_time = GetTimeSpan(atol(resp->last_login_time.c_str()));
	long online_time = GetCurrentTick() - m_login_time;

	int onlineHour = online_time / 3600;
	int onlineMin = (online_time % 3600) / 60;
	//lab_online_time->SetText(StringToWString(std::to_string(onlineHour) + "h" + std::to_string(onlineMin) + "m"));

}

ui::Control* MainForm::CreateControl(const std::wstring& pstrClass)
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

void MainForm::OnLoadEnd(int httpStatusCode)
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

void MainForm::OnBeforeContextMenu(CefRefPtr<CefContextMenuParams> params, CefRefPtr<CefMenuModel> model)
{
	model->Clear();
}

void MainForm::JumpToLoginForm()
{
	StopTimerTask();
	LoginForm::ShowCustomWindow(L"login", L"sidequest", L"loginform.xml");
	m_logout_flag = true;

	Close(1);
}

void MainForm::ProcPostTimer()
{
	int errCode = 0;
	vector<netfish::ProcInfo *> dest_vec_proc;

	dest_vec_proc = BeanAuth::getInstance()->get_proc_vec();

	PROCESSENTRY32 pe32;
	pe32.dwSize = sizeof(pe32);

	if (dest_vec_proc.size() <= 0) return;

	// 给系统内的所有进程拍一个快照
	HANDLE hProcessSnap = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hProcessSnap == INVALID_HANDLE_VALUE)
	{
		QLOG_ERR(L" CreateToolhelp32Snapshot调用失败！ \n");
		return;
	}

	Json::Value root;
	Json::Value arrayObj;
	Json::Value item;

	root["memberId"] = BeanAuth::getInstance()->get_member_id();
	root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
	root["storeId"] = BeanAuth::getInstance()->get_store_id();

	// 遍历进程快照，轮流显示每个进程的信息
	BOOL bMore = ::Process32First(hProcessSnap, &pe32);
	while (bMore)
	{
		//QLOG_PRO(L"Process Name is :{0}，ID:{1}")<<pe32.szExeFile<<pe32.th32ProcessID;

		//find szExeFile from vecProc
		string proc_name = WString2String(pe32.szExeFile);
		for (auto pos = dest_vec_proc.begin(); pos != dest_vec_proc.end(); ++pos) {
			if (_stricmp((*pos)->proc_name.c_str(), proc_name.c_str()) == 0) {
				item["id"] = (*pos)->id;
				item["processName"] = (*pos)->proc_name;
				item["gameName"] = (*pos)->game_name;

				arrayObj.append(item);  //添加新的数组成员
				break;
			}
		}
		bMore = ::Process32Next(hProcessSnap, &pe32);
	}

	root["items"] = arrayObj;
	std::string out = root.toStyledString();  //将Json对象序列化为字符串

											  //清除掉snapshot对象
	::CloseHandle(hProcessSnap);
	//upload
	SdkCall::getInstance()->uploadprocinfo(out, &errCode);
	if (errCode != 0) {
		QLOG_ERR(L"post proc info failed.");
	}

}

void MainForm::HeartTimer()
{
	Json::Reader reader;
	Json::Value  root;
	Json::Value  data_obj;
	Json::Value procArray;
	Json::Value taskArray;

	int errCode = 0;
	string param = BuildHeartBeatParam();
	QLOG_APP(L"heart request:{0}") << param;

	string out = SdkCall::getInstance()->heartbeat(param, &errCode);
	QLOG_APP(L"resp:{0}") << out;
	if (errCode == 0) {
		if (reader.parse(out, root)) {
			int code = root["code"].asInt();
			if (code == 200) {
				data_obj = root["data"];
				string rctCmd = data_obj["remoteCmd"].asString();
				float balance = atof(data_obj["balance"].asString().c_str());
				string lastLoginTime = data_obj["lastLoginTime"].asString();
				string memberId = data_obj["memberId"].asString();
				string consume = data_obj["consume"].asString();
				m_notify_msg = data_obj["notifyMsg"].asString();

				int remainDuration = atoi(data_obj["remainDuration"].asString().c_str());
				int freeDuration = atoi(data_obj["freeDuration"].asString().c_str());

				if (consume.size() > 0)
					BeanAuth::getInstance()->set_member_consume(atof(consume.c_str()));

				int iRctCmd = atoi(rctCmd.c_str());
				if (iRctCmd == 1 || iRctCmd == 2)
				{
					//check out
					int errCode = 0;
					Json::Value root;

					root["memberCode"] = BeanAuth::getInstance()->get_member_code();
					root["memberId"] = BeanAuth::getInstance()->get_member_id();
					root["storeId"] = std::to_string(SysCfg::getInstance()->get_store_id());
					root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
					string param = root.toStyledString();
					string out = SdkCall::getInstance()->checkout(param, &errCode);

					//提交日志
					Json::Value LogBody;

					LogBody["memberCode"] = BeanAuth::getInstance()->get_member_code();
					LogBody["content"] = out;
					LogBody["reason"] = "user remote control shutdown [111]";

					LogBody["storeId"] = std::to_string(SysCfg::getInstance()->get_store_id());
					LogBody["deviceIp"] = SysCfg::getInstance()->get_device_ip();
					param = LogBody.toStyledString();
					SdkCall::getInstance()->checkOutLog(param, &errCode);

#ifndef TEST_MODE 
					ShutDown(iRctCmd);
#endif
				}

				m_failure_count = 0;
				{
					cef_control_->CallJSFunction(L"jsFunctionInvoke", nbase::UTF8ToUTF16(out), ToWeakCallback([this](const std::string& json_result) {
						Json::Value values;
						Json::Reader reader;
						if (reader.parse(json_result, values))
						{
							std::wstring message = nbase::UTF8ToUTF16(values["message"].asString());
							ShowMsgBox(GetHWND(), MsgboxCallback(), message.c_str(), false);
						}
					}));
				}

				//update ui
				StdClosure cb = [=]() {
					if (balance <= 0 && remainDuration < 60) {
						//check out
						int err;
						Json::Value req;

						req["memberCode"] = BeanAuth::getInstance()->get_member_code();
						req["memberId"] = BeanAuth::getInstance()->get_member_id();
						req["storeId"] = std::to_string(SysCfg::getInstance()->get_store_id());
						req["deviceIp"] = SysCfg::getInstance()->get_device_ip();
						string reqStr = req.toStyledString();
						SdkCall::getInstance()->checkout(reqStr, &err);


						Json::Value LogBody;
						int errCode = 0;

						LogBody["memberCode"] = BeanAuth::getInstance()->get_member_code();
						LogBody["content"] = out;
						LogBody["reason"] = "user balance <= 0 && remainDuration < 60 [112]";

						LogBody["storeId"] = std::to_string(SysCfg::getInstance()->get_store_id());
						LogBody["deviceIp"] = SysCfg::getInstance()->get_device_ip();
						string param = LogBody.toStyledString();
						SdkCall::getInstance()->checkOutLog(param, &errCode);

						//JumpToLoginForm();
#ifndef TEST_MODE 
						ShutDown(PC_PowerOff);
#endif
					}
					else {
						if ((remainDuration < 300)&&(m_play_300_done == false)) {
							PlayWav(300);
							m_play_300_done = true;
						}
						else if ((remainDuration < 600) && (m_play_600_done == false)) {
							PlayWav(600);
							m_play_600_done = true;
						}
						else if ((remainDuration < 900) && (m_play_900_done == false)) {
							PlayWav(900);
							m_play_900_done = true;
						}
						else if ((remainDuration < 1800) && (m_play_1800_done == false)) {
							PlayWav(1800);
							m_play_1800_done = true;
						}
						//更新用户信息
						UpdateMemberInfo(balance, freeDuration);
					}
				};
				Post2UI(cb);

				return;
			}
		}
	}

	if (m_failure_count++ > m_heart_failure_threshold) {
		// lock screen
		StdClosure cb = [=]() {
			JumpToLoginForm();
		};
		Post2UI(cb);
	}
}

void MainForm::StopTimerTask()
{
	one_second_timer.Cancel();
}

void MainForm::OneSecondTimer()
{
	m_sec_count++;
	if (m_notify_msg.length() > 0)
	{
		if (m_sec_count % 2 == 0)
		{
			m_TrayIcon.SetIcon(IDI_ICON1);
		}
		else
		{
			m_TrayIcon.SetIcon(IDI_ICON2);
		}
	}
	
	//立即启动一次
	if (m_force_heartbeat) {
		HeartTimer();
		m_force_heartbeat = false;
		return;
	}

	if (m_sec_count % 60 == 0) {
		HeartTimer();
	}

	if (m_sec_count % m_proc_duration == 0) {
		ProcPostTimer();
	}
}
//未用该函数
void MainForm::CppOpenFileCall(const std::string&params, nim_comp::ReportResultFunction callback)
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
LPWSTR STDString2LPCWCH(const std::string strcs)
{
	UINT len = MultiByteToWideChar(CP_ACP, 0, strcs.c_str(), -1, NULL, 0);
	LPWSTR  wszasc = new WCHAR[len + 1];
	MultiByteToWideChar(CP_ACP, 0, strcs.c_str(), -1, wszasc, len);
	return wszasc;
}
std::string ws2s(const std::wstring& ws)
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
int MainForm::CppFunctionCall(const std::string&params, nim_comp::ReportResultFunction callback)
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
				std::string path = ws2s(temp);
				SHELLEXECUTEINFO  ShExecInfo = { 0 };
				ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
				ShExecInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
				ShExecInfo.hwnd = NULL;
				ShExecInfo.lpVerb = NULL;
				ShExecInfo.lpFile = string2LPCWSTR(path);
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
				std::string path = ws2s(temp);
				ShellExecute(NULL, L"open", string2LPCWSTR(path), NULL, NULL, SW_SHOWNORMAL);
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
					{
						Json::Value LogBody;
						int errCode = 0;

						LogBody["memberCode"] = BeanAuth::getInstance()->get_member_code();
						LogBody["content"] = "";
						LogBody["reason"] = "user signout [113]";

						LogBody["storeId"] = std::to_string(SysCfg::getInstance()->get_store_id());
						LogBody["deviceIp"] = SysCfg::getInstance()->get_device_ip();
						string param = LogBody.toStyledString();
						SdkCall::getInstance()->checkOutLog(param, &errCode);
					}
					
					JumpToLoginForm();
#else

					{
						Json::Value LogBody;
						int errCode = 0;

						LogBody["memberCode"] = BeanAuth::getInstance()->get_member_code();
						LogBody["content"] = "";
						LogBody["reason"] = "user signout [113]";

						LogBody["storeId"] = std::to_string(SysCfg::getInstance()->get_store_id());
						LogBody["deviceIp"] = SysCfg::getInstance()->get_device_ip();
						string param = LogBody.toStyledString();
						SdkCall::getInstance()->checkOutLog(param, &errCode);
					}
					ShutDown(PC_PowerOff);
#endif
				};
				Post2UI(cb);
#endif


				return 1;

			}
			else if (cmd == L"trayon")
			{
				this->ShowWindow(false);
			}
			if (callback)
				callback(false, R"({"message": "Call C++ function successfully."})");

		}
	}
	return 0;
}
LPCWSTR MainForm::string2LPCWSTR(std::string stdstr) {

	size_t strsize = stdstr.length() + 1;
	size_t convertedChars = 0;
	wchar_t *wcstring = (wchar_t *)malloc(sizeof(wchar_t)*(stdstr.length() - 1));
	mbstowcs_s(&convertedChars, wcstring, strsize, stdstr.c_str(), _TRUNCATE);
	return wcstring;
}

void MainForm::ShowMessage(const std::string&params, nim_comp::ReportResultFunction callback)
{
	Json::Value values;
	Json::Reader reader;
	if (reader.parse(params.c_str(), values))
	{
		if (values.isMember("message"))
		{
			std::wstring message = nbase::UTF8ToUTF16(values["message"].asString());
			std::wstring content = nbase::StringPrintf(L"Received Msg From JS: %s", message.c_str());
			ShowMsgBox(GetHWND(), MsgboxCallback(), content, false,L"test",false);

			if (callback)
				callback(false, R"({"message": "Call C++ function successfully."})");
		}
	}
}

bool MainForm::OnMenuCommand(CefRefPtr<CefContextMenuParams> params, int command_id, CefContextMenuHandler::EventFlags event_flags)
{
	return false;
}

void MainForm::OnTitleChange(const std::wstring& title)
{}
void MainForm::OnUrlChange(const std::wstring& url)
{}
bool MainForm::OnLinkClick(const std::wstring& url)
{
	return true;

}
CefRequestHandler::ReturnValue MainForm::OnBeforeNavigate(CefRefPtr<CefRequest> request, bool is_redirect)
{
	return RV_CONTINUE;
}
void MainForm::OnLoadingStateChange(bool isLoading, bool canGoBack, bool canGoForward)
{}
void MainForm::OnLoadStart()
{}

void MainForm::OnLoadError(CefLoadHandler::ErrorCode errorCode, const CefString& errorText, const CefString& failedUrl)
{
}
void MainForm::OnAfterCreated(CefRefPtr<CefBrowser> browser)
{
	cef_control_->RegisterCppFunc(L"showCppMessage2", nbase::Bind(&MainForm::ShowMessage, this, std::placeholders::_1, std::placeholders::_2));

	cef_control_->RegisterCppFunc(L"cppFunctionInvoke", nbase::Bind(&MainForm::CppFunctionCall, this, std::placeholders::_1, std::placeholders::_2));

}
void MainForm::OnBeforeClose(CefRefPtr<CefBrowser> browser)
{}

void MainForm::ShowDevView()
{}
void MainForm::OnDevToolVisibleChange(bool visible)
{}