#include "stdafx.h"
#include "RewardProvider.h"
using namespace netfish;

HomePage::HomePage(const std::wstring& class_name, const std::wstring& theme_directory, const std::wstring& layout_xml)
	: class_name_(class_name)
	, theme_directory_(theme_directory)
	, layout_xml_(layout_xml)
{
	m_sec_count = 0;

	m_force_heartbeat = true;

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

   //Normal，Golden，Platinum，Diamond，Corporate
	m_memberlevel = 0;
	m_memberlevel_map.insert(pair<int, wstring>(0, L"home/member/vip/normal.png"));
	m_memberlevel_map.insert(pair<int, wstring>(1, L"home/member/vip/golden.png"));
	m_memberlevel_map.insert(pair<int, wstring>(2, L"home/member/vip/platinum.png"));
	m_memberlevel_map.insert(pair<int, wstring>(3, L"home/member/vip/diamond.png"));
	m_memberlevel_map.insert(pair<int, wstring>(4, L"home/member/vip/corporate.png"));

	m_memberlevel_map2.insert(pair<int, wstring>(0, L"home/checkout/sx.png"));
	m_memberlevel_map2.insert(pair<int, wstring>(1, L"home/checkout/hj.png"));
	m_memberlevel_map2.insert(pair<int, wstring>(2, L"home/checkout/zs.png"));
	m_memberlevel_map2.insert(pair<int, wstring>(3, L"home/checkout/wz.png"));
	m_memberlevel_map2.insert(pair<int, wstring>(4, L"home/checkout/wz.png"));

	m_proc_duration = SysCfg::getInstance()->get_procreport_interval();
	if (m_proc_duration == 0) 
	{
		m_proc_duration = 15 * 60 * 1000;
	}

}


HomePage::~HomePage()
{
}


std::wstring HomePage::GetSkinFolder()
{
	return theme_directory_;
}

std::wstring HomePage::GetSkinFile()
{
	return layout_xml_;
}

std::wstring HomePage::GetWindowClassName() const
{
	return class_name_;
}

void HomePage::InitWindow()
{

	m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&HomePage::OnClicked, this, std::placeholders::_1));

	lab_store_name = dynamic_cast<ui::Label*>(FindControl(L"store_name"));
	lab_pc_number = dynamic_cast<ui::Label*>(FindControl(L"pc_no"));
	lab_member_name = dynamic_cast<ui::Label*>(FindControl(L"member_name"));
	ctl_member_header = dynamic_cast<ui::Control*>(FindControl(L"profilePhoto"));
	ctl_member_level = dynamic_cast<ui::Control*>(FindControl(L"vipLevel"));
	lab_account_balance = dynamic_cast<ui::Label*>(FindControl(L"account_balance"));
	lab_online_time = dynamic_cast<ui::Label*>(FindControl(L"online_time"));
	lab_free_time = dynamic_cast<ui::Label*>(FindControl(L"free_time"));

	btn_lockpc = dynamic_cast<ui::ButtonBox*>(FindControl(L"btn_lock_pc"));
	btn_checkout = dynamic_cast<ui::ButtonBox*>(FindControl(L"btn_check_out"));
	btn_packnight = dynamic_cast<ui::ButtonBox*>(FindControl(L"btn_pack_night"));
	btn_topup = dynamic_cast<ui::ButtonBox*>(FindControl(L"btn_top_up"));

	btn_shop = dynamic_cast<ui::Button*>(FindControl(L"btn_shopping"));
	btn_wangyu_download = dynamic_cast<ui::Button*>(FindControl(L"btn_wangyoo_app_download"));
	btn_wangyu_index = dynamic_cast<ui::Button*>(FindControl(L"btn_wangyoo_index"));

	m_pRewardList = dynamic_cast<VirtualTileBox*>(FindControl(L"list"));

	vbox_cef = dynamic_cast<ui::VBox*>(FindControl(L"vbox_cef"));

	ad_title = dynamic_cast<ui::RichEdit*>(FindControl(L"ad_title"));
	ad_content = dynamic_cast<ui::VBox*>(FindControl(L"ad_content"));

	// 从 XML 中查找cef 控件
	cef_control_ = dynamic_cast<nim_comp::CefControlBase*>(FindControl(L"cef_control"));

	// 监听页面加载完毕通知
	cef_control_->AttachLoadEnd(nbase::Bind(&HomePage::OnLoadEnd, this, std::placeholders::_1));

	//监听右键
	cef_control_->AttachBeforeContextMenu(nbase::Bind(&HomePage::OnBeforeContextMenu, this, std::placeholders::_1, std::placeholders::_2));

	// 加载url
	char paramData[256];

	snprintf(paramData, sizeof(paramData), 
		"%s?data={\"store_id\":%d,\"memberCode\":\"%s\",\"deviceIp\":\"%s\",\"member_id\":\"%s\",\"authCode\":\"%s\"}",SysCfg::getInstance()->get_shopping_url().c_str(), atoi(BeanAuth::getInstance()->get_store_id().c_str()),
		BeanAuth::getInstance()->get_member_code().c_str(), SysCfg::getInstance()->get_device_ip().c_str(),BeanAuth::getInstance()->get_member_id().c_str(), BeanAuth::getInstance()->get_auth_code().c_str());

//	cef_control_->LoadURL(L"http://114.117.196.149/admin/shop-mall/index");
	cef_control_->LoadURL(StringToWString(paramData));

	cef_control_->SetFocus();

	//update text

	lab_pc_number->SetText(StringToWString(BeanAuth::getInstance()->get_member_pc_no()));

	m_memberlevel = BeanAuth::getInstance()->get_member_level();
	lab_store_name->SetText(StringToWString(SysCfg::getInstance()->get_store_name()));
	lab_member_name->SetText(StringToWString(BeanAuth::getInstance()->get_member_name()));
	ctl_member_level->SetBkImage(m_memberlevel_map[m_memberlevel]);
	
	std::wstring member_photo = GetMemberPhoto();
	if (IsFilePathExist(member_photo, false)) {
		ctl_member_header->SetBkImage(member_photo);
	}

	char balance_str[21];
	//snprintf(balance_str, sizeof(balance_str), "$%.2f", BeanAuth::getInstance()->get_member_balance()/100.0);
	snprintf(balance_str, sizeof(balance_str), "%.2f", BeanAuth::getInstance()->get_member_balance() / 100.0);

	lab_account_balance->SetText(StringToWString(balance_str));

	int freeHour = BeanAuth::getInstance()->get_member_free_duration() / 3600;
	int freeMin = (BeanAuth::getInstance()->get_member_free_duration()%3600) / 60;
	lab_free_time->SetText(StringToWString(std::to_string(freeHour) + "h" + std::to_string(freeMin) + "m"));

	//long online_time =  GetTimeSpan(atol(resp->last_login_time.c_str()));
	long online_time = GetCurrentTick() - m_login_time;
	int onlineHour = online_time / 3600;
	int onlineMin = (online_time % 3600) / 60;
	lab_online_time->SetText(StringToWString(std::to_string(onlineHour) + "h" + std::to_string(onlineMin) + "m"));

	RewardInit();
    StartTimerTask();	

	vbox_cef->SetVisible(true);
}

void HomePage::StartTimerTask()
{
#if 0
	//启动心跳定时器
	heart_timer_.Cancel();
	StdClosure task = nbase::Bind(&HomePage::HeartTimer, this);
	nbase::ThreadManager::PostRepeatedTask(kThreadHeart, heart_timer_.ToWeakCallback(task), nbase::TimeDelta::FromMilliseconds(m_heart_duration));
	//立即启动一次
	nbase::ThreadManager::PostTask(task);
	//启动进程推送定时器
	proc_post_timer_.Cancel();
	task = nbase::Bind(&HomePage::ProcPostTimer, this);
	nbase::ThreadManager::PostRepeatedTask(kThreadProc, proc_post_timer_.ToWeakCallback(task), nbase::TimeDelta::FromMilliseconds(m_proc_duration));
	//广告定时器
	advert_timer_.Cancel();
	task = nbase::Bind(&HomePage::AdvertTimer, this);
	nbase::ThreadManager::PostRepeatedTask(kThreadProc, advert_timer_.ToWeakCallback(task), nbase::TimeDelta::FromMilliseconds(m_advert_duration));
	//立即启动一次
	nbase::ThreadManager::PostTask(task);

#endif
	one_second_timer.Cancel();
	StdClosure task = nbase::Bind(&HomePage::OneSecondTimer, this);
	nbase::ThreadManager::PostRepeatedTask(kThreadHeart, one_second_timer.ToWeakCallback(task), nbase::TimeDelta::FromMilliseconds(1000));
}

void HomePage::RewardInit()
{
	m_reward_Tasks.clear();
	RewardTask item;
	item.nId = 0;
	item.nType = Type_SJ;
	item.focus = 0;
	item.maxLevel = 0;
	item.normal_ico = L"home/reward/online_reward_normal.png";
	item.hot_ico = L"home/reward/online_reward_hot.gif";
	item.sName = L"On-line";// L"上机奖励";
	item.sDesc = StringToWString(SysCfg::getInstance()->get_reward_default_tips());
	m_reward_Tasks.emplace_back(item);

	item.nId = 1;
	item.nType = Type_LJXF;
	item.maxLevel = 0;
	item.focus = 0;
	item.sDesc = StringToWString(SysCfg::getInstance()->get_reward_default_tips());
	item.normal_ico = L"home/reward/cumulative_consumption_normal.png";
	item.hot_ico = L"home/reward/cumulative_consumption_hot.gif";
	item.sName = L"Perchase";// L"累计消费";
	m_reward_Tasks.emplace_back(item);

	item.nId = 2;
	item.nType = Type_CZ;
	item.focus = 0;
	item.maxLevel = 0;
	item.normal_ico = L"home/reward/recharge_reward_normal.png";
	item.hot_ico = L"home/reward/recharge_reward_hot.gif";
	item.sName = L"Top Up";// L"充值奖励";
	item.sDesc = StringToWString(SysCfg::getInstance()->get_reward_default_tips());
	m_reward_Tasks.emplace_back(item);

	m_DataProvider = new RewardProvider;
	m_DataProvider->SetData(3, m_reward_Tasks);
	m_DataProvider->SetOnItemClick(nbase::Bind(&HomePage::OnRewardItemClick, this,
		std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5, std::placeholders::_6, std::placeholders::_7));
	m_pRewardList->SetDataProvider(m_DataProvider);
}

void HomePage::OnRewardItemClick(int nType,int isFocus, int x, int y, int w, int h,std::wstring& sDesc)
{
	if (isFocus) {
		//领取奖励
		int errCode = 0;
		Json::Value root;
		Json::Value rewardList;

		root["memberCode"] = BeanAuth::getInstance()->get_member_code();
		root["memberId"] = BeanAuth::getInstance()->get_member_id();
		root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
		root["storeId"] = SysCfg::getInstance()->get_store_id();
		for (int i = 0; i < m_reward_list.size(); i++) {
			if (m_reward_list[i]["type"] == nType) {
				rewardList.append(m_reward_list[i]);
			}
		}
		root["rewardList"] = rewardList;

		string param = root.toStyledString();
		string out = SdkCall::getInstance()->rewardsave(param, &errCode);
		if (errCode == 0) {
			Json::Reader reader;
			Json::Value  root;
			if (reader.parse(out, root)) {
				int code = root["code"].asInt();
				if (code == 200) {
					m_DataProvider->UpdateIcon(nType, 0);
				}
				else {
					nim_comp::Toast::ShowToast(StringToWString(root["msg"].asString()), 3000, GetHWND());
				}
			}
		}
		else {
			nim_comp::Toast::ShowToast(L"submit reward failure!", 2000, GetHWND());
		}

	}
	RECT rect;
	::GetWindowRect(GetHWND(), &rect);

	//reward::Toast::ShowToast(rect.left+x+w/2 - 90,rect.top + y - 55 ,180,53,sDesc, 3000, GetDesktopWindow());
	reward::Toast::ShowToast(rect.left + x + w / 2 , rect.top + y - 55, 0, 53, sDesc, 3000, GetDesktopWindow());

}

LRESULT HomePage::OnClose(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	//PostQuitMessage(0L);
	if ((uMsg == WM_CLOSE) && (m_logout_flag == false)) {
	bHandled = true;
	return bHandled;
	}

	return __super::OnClose(uMsg, wParam, lParam, bHandled);
}

void HomePage::CreateForm()
{
	this->Create(GetDesktopWindow(), class_name_.c_str(), WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX , 0);
	//this->Create(GetDesktopWindow(), class_name_.c_str(), UI_WNDSTYLE_FRAME, WS_EX_STATICEDGE | WS_EX_APPWINDOW, 0);

	//HICON hIcon = ::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON1));
	//::SendMessage(GetHWND(), STM_SETICON, IMAGE_ICON, (LPARAM)(UINT)hIcon);

	RECT rect;
	::GetWindowRect(GetHWND(), &rect);
	int w = rect.right - rect.left;
	int h = rect.bottom - rect.top;

	//HWND_BOTTOM   :将窗口置于Z序的底部，值为1
	//HWND_NOTOPMOST    :将窗口置于所有非顶层窗口之上，即使窗口未被激活窗口也保持顶级位置，值为-2
	//HWND_TOP   ：将窗口置于Z序的顶部，值为0；
	//HWND_TOPMOST ：将窗口置于所有非顶层窗口之上，即使窗口未被激活窗口也将保持顶级位置，值为-1
	//SWP_NOSIZE  固定size,和cx,cy没有任何关系
	//::SetWindowPos(m_hWnd, HWND_BOTTOM, GetSystemMetrics(SM_CXSCREEN) - w, 0, w, h, SWP_NOACTIVATE);
	CenterWindow();
	this->ShowWindow();


	//::SetWindowPos(m_hWnd, HWND_BOTTOM, 35, 42, 1885, 1007, SWP_NOACTIVATE);

}

void HomePage::OnCheckOut(checkout::MsgBoxRet ret)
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
						ShutDown(PC_PowerOff);
						
					}
					else {
						nim_comp::Toast::ShowToast(StringToWString(root["msg"].asString()), 3000, GetHWND());
					}
				}
			}
			else {
				nim_comp::Toast::ShowToast(L"access server exception", 3000, GetHWND());
			}
		};
		Post2UI(cb);
	}
	
}

void HomePage::OnTopUp()
{
	m_force_heartbeat = true;
}

bool HomePage::OnClicked(ui::EventArgs* arg)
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
		wstring totalprice = nbase::StringPrintf(L"%.2f", BeanAuth::getInstance()->get_member_consume()/100.0);
		wstring starttime = GetTimeByTick(atol(BeanAuth::getInstance()->get_member_login_time().c_str()));
		wstring endtime = GetTimeByTick(GetCurrentTick());
		wstring servicelength = nbase::StringPrintf(L"%dMins", (GetCurrentTick() - atoi(BeanAuth::getInstance()->get_member_login_time().c_str())) / 60);
		wstring balance = nbase::StringPrintf(L"%.2f", BeanAuth::getInstance()->get_member_balance() / 100.0);
		wstring accountno =  StringToWString(BeanAuth::getInstance()->get_member_code());
		checkout::MsgboxCallback cb = nbase::Bind(&HomePage::OnCheckOut, this, std::placeholders::_1);
		cb = ToWeakCallback(cb);

		checkout::ShowMsgBox(GetHWND(), cb, m_memberlevel_map2[m_memberlevel],
			subtotal,tax,totalprice,starttime,endtime,servicelength,accountno,balance,L"YES",L"NO");


	}
	else if (name == L"btn_pack_night") {
		nim_comp::ShowMsgBox(GetHWND(), nim_comp::MsgboxCallback(), L"pack night", false, L"测试", false);
	}
	else if (name == L"btn_top_up") {
		netfish::TopUpCallback cb = nbase::Bind(&HomePage::OnTopUp, this);
		cb = ToWeakCallback(cb);

		netfish::ShowTopUpBox(GetHWND(),cb, L"top up", false, L"top up", false);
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
		netfish::ShowSideQuestDownloadBox(GetHWND(), L"sidequest download",false);
	}
	else if (name == L"btn_wangyoo_index") {
		wstring index = StringToWString(SysCfg::getInstance()->get_sidequest_index());
		ShellExecute(NULL, L"open",index.c_str() , NULL, NULL, SW_SHOWNORMAL);
	}

	return true;
}

LRESULT HomePage::OnNcCalcSize(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	return 0;
}

LRESULT HomePage::MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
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

void HomePage::ScreenToClientEx(POINT &pt)
{
	RECT rt;
	GetWindowRect(m_hWnd, &rt);
	pt.x -= rt.left;
	pt.y -= rt.top;
	
}

LRESULT HomePage::OnLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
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

LRESULT HomePage::OnLButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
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

LRESULT HomePage::OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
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

LRESULT HomePage::OnNcHitTest(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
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

std::string HomePage::BuildHeartBeatParam()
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

void HomePage::UpdateMemberInfo(float balance, int free_duration)
{
	char balance_str[21];
	//snprintf(balance_str, sizeof(balance_str), "$%.2f", balance/100.0);
	snprintf(balance_str, sizeof(balance_str), "%.2f", balance / 100.0);

	lab_account_balance->SetText(StringToWString(balance_str));
	BeanAuth::getInstance()->set_member_balance(balance);

	int freeHour = free_duration / 3600;
	int freeMin = (free_duration % 3600) / 60;
	lab_free_time->SetText(StringToWString(std::to_string(freeHour) + "h" + std::to_string(freeMin) + "m"));

	//long online_time = GetTimeSpan(atol(resp->last_login_time.c_str()));
	long online_time = GetCurrentTick() - m_login_time;

	int onlineHour = online_time / 3600;
	int onlineMin = (online_time % 3600)/60;
	lab_online_time->SetText(StringToWString(std::to_string(onlineHour) + "h" + std::to_string(onlineMin) + "m"));

}

void HomePage::UpdateMemberReward(Json::Value rewardList)
{
	int maxLevel_SJ = -1; //上机
	int maxLevel_CZ = -1; //充值
	int maxLevel_LJXF = -1; //累计消费

	string sj_reward_desc;
	string cz_reward_desc;
	string ljxf_reward_desc;

	for (int i = 0; i<rewardList.size(); i++)
	{
		if (rewardList[i]["type"].asInt() == Type_SJ) {
			//上机奖励
			maxLevel_SJ = rewardList[i]["level"].asInt();
		}else if (rewardList[i]["type"].asInt() == Type_CZ) {
			//充值奖励
			maxLevel_CZ = rewardList[i]["level"].asInt();
		}else if (rewardList[i]["type"].asInt() == Type_LJXF) {
			//累计消费奖励
			maxLevel_LJXF = rewardList[i]["level"].asInt();
		}
	}

	if (maxLevel_SJ != -1) {
		sj_reward_desc = BeanAuth::getInstance()->get_desc_by_reward_type_level(Type_SJ, maxLevel_SJ);
		m_DataProvider->ChangeTaskFocusInfo(Type_SJ,maxLevel_SJ, 1, StringToWString(sj_reward_desc));
	}

	if (maxLevel_CZ != -1) {
		cz_reward_desc = BeanAuth::getInstance()->get_desc_by_reward_type_level(Type_CZ, maxLevel_CZ);
		m_DataProvider->ChangeTaskFocusInfo(Type_CZ, maxLevel_CZ, 1, StringToWString(cz_reward_desc));
	}

	if (maxLevel_LJXF != -1) {
		ljxf_reward_desc = BeanAuth::getInstance()->get_desc_by_reward_type_level(Type_LJXF, maxLevel_LJXF);
		m_DataProvider->ChangeTaskFocusInfo(Type_LJXF, maxLevel_LJXF, 1, StringToWString(ljxf_reward_desc));
	}
}

ui::Control* HomePage::CreateControl(const std::wstring& pstrClass)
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

void HomePage::OnLoadEnd(int httpStatusCode)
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

void HomePage::OnBeforeContextMenu(CefRefPtr<CefContextMenuParams> params, CefRefPtr<CefMenuModel> model)
{
	model->Clear();
}

void HomePage::JumpToLoginForm()
{
	StopTimerTask();
	LoginForm::ShowCustomWindow(L"login", L"netfish", L"login.xml");
	m_logout_flag = true;

	Close(1);
}

void HomePage::AdvertTimer()
{	
	StdClosure cb = [=]() {
		PlayAdvert();
	};
	Post2Advert(cb);
}

void HomePage::PlayAdvert()
{
	//如果心跳包里面有通告消息，应该先显示通告消息
	//TODO:
	//如果没有通告消息，则轮流播放广告
	bool isExist = false;

	vector<AdInfo*>  vec_advert = BeanAuth::getInstance()->get_advert_vec();
	if (vec_advert.size() == 0) {
		return;
	}
	if (m_advert_play_index == vec_advert.size()) {
		m_advert_play_index = 0;
	}

	AdInfo*  adInfo = vec_advert[m_advert_play_index++];
	string title = adInfo->name;
	string picName = GetFileNameByUrl(adInfo->url);
	wstring picPath = GetDownloadDir() + L"\\" + StringToWString(picName);

	if (picName.size() > 0) {
		if (IsFilePathExist(GetDownloadDir(), true)) {
			if (IsFilePathExist(picPath, false)) {
				isExist = true;
			}else {
				//download 
				string picPath_ = WString2String(picPath);
				FILE *fd = fopen(picPath_.c_str(), "wb");
				if (fd) {
					int errCode = SdkCall::getInstance()->download(adInfo->url, fd);
					if (errCode == 0) {
						isExist = true;
					}
					fclose(fd);

					if (errCode != 0) {
						//remvoe file
						DeleteFile(picPath.c_str());
					}
				}else {
					QLOG_ERR(L"open file:{0} failed") << picPath;
				}
			}
		}
		else {
			QLOG_ERR(L"download dir:{0} is not exist") << GetDownloadDir();
		}
	}

	StdClosure cb = [=]() {
#if 1
		if (isExist) {
			ad_content->RemoveAll();
			m_http_link = StringToWString(adInfo->link);
			ui::Label* label_ad_content = new ui::Label;
			label_ad_content->SetHorAlignType(ui::kHorAlignCenter);
			label_ad_content->SetBkImage(picPath);
			int w = ad_content->GetFixedWidth();
			int h = ad_content->GetFixedHeight();
			label_ad_content->SetFixedHeight(h);
			label_ad_content->SetFixedWidth(w);

			label_ad_content->AttachButtonUp([this, label_ad_content](ui::EventArgs* args) {
				//link
				ShellExecute(NULL, L"open", m_http_link.c_str(), NULL, NULL, SW_SHOWNORMAL);
				return true;
			});
			ad_content->Add(label_ad_content);
		}
		else {
			if (adInfo->content.size() > 0) {
				ad_content->RemoveAll();

				ui::RichEdit* edit_content = new ui::RichEdit;
				edit_content->SetEnabled(false);
				edit_content->SetText(StringToWString(adInfo->content));
				edit_content->SetMouseEnabled(false);
				edit_content->SetReadOnly(true);
				edit_content->SetRich(false);
				ad_content->Add(edit_content);

			}
		}
#endif
		ad_title->SetText(StringToWString(title));
	};

	Post2UI(cb);
}

void HomePage::ProcPostTimer()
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

void HomePage::HeartTimer()
{
	Json::Reader reader;
	Json::Value  root;
	Json::Value  data_obj;
	Json::Value procArray;
	Json::Value taskArray;

	int errCode = 0;
	string param = BuildHeartBeatParam();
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
				int remainDuration = atoi(data_obj["remainDuration"].asString().c_str());
				int freeDuration = atoi(data_obj["freeDuration"].asString().c_str());

				if (consume.size() > 0)
					BeanAuth::getInstance()->set_member_consume(atof(consume.c_str()));

				m_reward_list = data_obj["rewardList"];
				//UpdateMemberReward(m_reward_list);
				//TODO: lock it
				m_server_response = out;

				m_failure_count = 0;

				//update ui
				StdClosure cb = [=]() {
					if (balance <= 0 && remainDuration <= 0) {
						//check out
						int err;
						Json::Value req;

						req["memberCode"] = BeanAuth::getInstance()->get_member_code();
						req["memberId"] = BeanAuth::getInstance()->get_member_id();
						req["storeId"] = std::to_string(SysCfg::getInstance()->get_store_id());
						req["deviceIp"] = SysCfg::getInstance()->get_device_ip();
						string reqStr = req.toStyledString();
						SdkCall::getInstance()->checkout(reqStr, &err);
						JumpToLoginForm();
					}
					else {
						if (remainDuration < 300) {
							PlayWav(300);
						}
						else if (remainDuration < 600) {
							PlayWav(600);

						}
						else if (remainDuration < 900) {
							PlayWav(900);

						}
						else if (remainDuration < 180000) {
							PlayWav(1800);
						}
						//更新用户信息
						UpdateMemberInfo(balance, freeDuration);
						//更新奖励信息
						UpdateMemberReward(m_reward_list);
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

void HomePage::StopTimerTask()
{
#if 0
	proc_post_timer_.Cancel();
	heart_timer_.Cancel();
	advert_timer_.Cancel();
#endif
	one_second_timer.Cancel();
}

void HomePage::OneSecondTimer()
{
	m_sec_count++;
	//立即启动一次
	if (m_force_heartbeat) {
		HeartTimer();
		m_force_heartbeat = false;
		return;
	}

	if (m_force_play_advert) {
		AdvertTimer();
		m_force_play_advert = false;
		return;
	}
	if (m_sec_count % 60 == 0) {
		HeartTimer();
	}
	
	if (m_sec_count % 6 == 0) {
		AdvertTimer();
	}
	
	if (m_sec_count % m_proc_duration == 0) {
		ProcPostTimer();
	}
	/*else if (m_sec_count % 1200 == 0) {
		ProcPostTimer();
	}*/
}