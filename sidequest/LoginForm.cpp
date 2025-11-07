#include "stdafx.h"
using namespace netfish;

std::mutex m_mutex;

LoginForm::LoginForm(const std::wstring& class_name, const std::wstring& theme_directory, const std::wstring& layout_xml)
	: class_name_(class_name)
	, theme_directory_(theme_directory)
	, layout_xml_(layout_xml)
{

	m_timems_delay = 1000;
	m_count_down = 0;
	m_login_over = false;
	m_esc_quit = false;
	m_ws_connect_complete = false;

	web_socket_ = NULL;
	m_jump_home = false;
}


LoginForm::~LoginForm()
{
}

std::wstring LoginForm::GetSkinFolder()
{
	return theme_directory_;
}

std::wstring LoginForm::GetSkinFile()
{
	return layout_xml_;
}

std::wstring LoginForm::GetWindowClassName() const
{
	return class_name_;
}

void LoginForm::InitWindow()
{
	m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&LoginForm::OnClicked, this, std::placeholders::_1));

	lb_count_down = dynamic_cast<ui::Label*>(FindControl(L"lb_count_down"));
	et_user_id = dynamic_cast<ui::RichEdit*>(FindControl(L"editId"));
	et_user_pwd = dynamic_cast<ui::RichEdit*>(FindControl(L"userPwd"));
	et_book_name_ = dynamic_cast<ui::RichEdit*>(FindControl(L"lb_bookName"));
	btn_qrcode_ = dynamic_cast<ui::Button*>(FindControl(L"btnQrcode"));
	btn_forget_ = dynamic_cast<ui::Button*>(FindControl(L"btnForget"));

	et_user_id->SetCaretColor(L"white");
	et_user_id->CreateCaret(4, 30);
	et_user_pwd->SetCaretColor(L"white");
	et_user_pwd->CreateCaret(4, 30);

	lb_count_down->SetText(L"Login Countdown 05:00");

	hbox_qrcode = dynamic_cast<ui::HBox*>(FindControl(L"qrcode_box"));

	lb_qrcode = dynamic_cast<ui::Label*>(FindControl(L"lab_qrcode"));

	hbox_qrcode->SetVisible(false);
	if (SysCfg::getInstance()->get_qrcode_enable() == 0) {
		btn_qrcode_->SetVisible(false);
		lb_qrcode->SetVisible(false);
	}
	StartTask();
	//初始化标志
	SysCfg::getInstance()->set_new_passwd_box_flag(0);

	//test
	/*netfish::BookingTipsBoxShow(GetHWND(),
		StringToWString("123456"),
		StringToWString("this is title"));*/

		//netfish::NewPasswdBoxShow(GetHWND(),
		//	StringToWString("123456"),
		//	StringToWString("this is title"));

		//netfish::ForgetPasswdBoxShow(GetHWND(),
		//	StringToWString("123456"),
		//	StringToWString("123456"),
		//	StringToWString("admin"),
		//	StringToWString("this is title"));
		//end
		//开机初始化
		//sgClientInit();

	SetHook();
	// 新增：将光标自动设置到用户ID输入框
	// 方法1：直接设置焦点
	et_user_id->SetFocus();

}

void LoginForm::ShowQrCode()
{
	int control_left = btn_qrcode_->GetPos().left;
	int control_width = btn_qrcode_->GetWidth();
	int control_top = btn_qrcode_->GetPos().top;

	int box_width = hbox_qrcode->GetFixedWidth();
	int box_height = hbox_qrcode->GetFixedHeight();

	int pos_x = control_left + control_width / 2 - box_width / 2;
	int pos_y = control_top - 8 - box_height;

	ui::UiRect rc, rc_margin;
	//rc.top = pos_y;
	//rc.left = pos_x;
	//rc.right = pos_x + box_width;
	//rc.bottom = pos_y + box_height;
	//hbox_qrcode->SetPos(rc);

	rc_margin.top = pos_y;
	rc_margin.left = pos_x;
	rc_margin.right = 0;
	rc_margin.bottom = 0;
	hbox_qrcode->SetMargin(rc_margin);
	Invalidate(rc);

	hbox_qrcode->SetVisible(true);

	std::wstring resPath = ui::GlobalManager::GetResourcePath();
	resPath = resPath + theme_directory_ + L"//temp.bmp";

	std::string qrcodePath = WString2String(resPath);
	int picWidth = 0;
	//ip@storeid@timestamp
	std::string sourceUrl = "qlogin@" + SysCfg::getInstance()->get_device_ip() + "@" + std::to_string(SysCfg::getInstance()->get_store_id()) + "@" + std::to_string(GetCurrentTick());
	ProduceQrcode(sourceUrl, qrcodePath, &picWidth);
	if (picWidth != 0)
	{
		lb_qrcode->SetBkImage(L"temp.bmp");
	}
}


LRESULT LoginForm::OnClose(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if ((uMsg == WM_CLOSE) && (m_esc_quit == true)) {

		PostQuitMessage(0L);
		return __super::OnClose(uMsg, wParam, lParam, bHandled);
	}
	else if ((uMsg == WM_CLOSE) && (m_login_over == true)) {
		UnHook();
		return __super::OnClose(uMsg, wParam, lParam, bHandled);
	}
	else {
		bHandled = true;
		return bHandled;
	}
}


void LoginForm::CreateForm()
{
	//window->Create(NULL, class_name.c_str(), WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, 0);

	HWND hwnd = this->Create(GetDesktopWindow(), class_name_.c_str(), UI_WNDSTYLE_FRAME, WS_EX_STATICEDGE | WS_EX_APPWINDOW, 0);

	this->CenterWindow();
	this->ShowWindow();


	//RECT rect;
	//GetWindowRect(hwnd, &rect);
	//POINT point = { rect.left, rect.top }; //按钮的左上角屏幕坐标
	//ScreenToClient(hwnd, &point);

	//QLOG_ERR(L"wnd width:{0} wnd height:{1}") <<rect.right-rect.left<< rect.bottom - rect.top;

	//QLOG_ERR(L"scr width:{0} scr height:{1}") << GetSystemMetrics(SM_CXSCREEN)<< GetSystemMetrics(SM_CYSCREEN);

#ifdef TEST_MODE
	//SetWindowLong(this->GetHWND(), GWL_STYLE, WS_VISIBLE | WS_CHILD | WS_POPUP);
	//SetWindowPos(this->GetHWND(), HWND_TOPMOST, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), SWP_SHOWWINDOW);
	SetWindowPos(this->GetHWND(), NULL, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), SWP_SHOWWINDOW);

#else
	SetWindowLong(this->GetHWND(), GWL_STYLE, WS_VISIBLE | WS_CHILD | WS_POPUP);
	SetWindowPos(this->GetHWND(), HWND_TOPMOST, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), SWP_SHOWWINDOW);
#endif	

	sgClientInit();
}

void LoginForm::ShowCustomWindow(const std::wstring& class_name, const std::wstring& theme_directory, const std::wstring& layout_xml)
{
	LoginForm* window = new LoginForm(class_name, theme_directory, layout_xml);

	window->Create(GetDesktopWindow(), class_name.c_str(), UI_WNDSTYLE_FRAME, WS_EX_STATICEDGE | WS_EX_APPWINDOW, 0);

	window->CenterWindow();
	window->ShowWindow();
#ifdef TEST_MODE
	//SetWindowLong(window->GetHWND(), GWL_STYLE, WS_VISIBLE | WS_CHILD | WS_POPUP);
	//SetWindowPos(window->GetHWND(), HWND_TOPMOST, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), SWP_SHOWWINDOW);
	//SetWindowPos(window->GetHWND(), NULL, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), SWP_SHOWWINDOW);

#else
	SetWindowLong(window->GetHWND(), GWL_STYLE, WS_VISIBLE | WS_CHILD | WS_POPUP);
	SetWindowPos(window->GetHWND(), HWND_TOPMOST, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), SWP_SHOWWINDOW);
#endif

}

//BOOL  LoginForm::ShutDown()
//{
//	HANDLE hToken;
//	if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken))
//		return(FALSE);
//
//	// 获取关闭特权的LUID
//	TOKEN_PRIVILEGES tkp;
//	LookupPrivilegeValue(NULL, SE_SHUTDOWN_NAME, &tkp.Privileges[0].Luid);
//
//	tkp.PrivilegeCount = 1;  // one privilege to set    
//	tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
//
//	// 获取此过程的关闭特权。
//	AdjustTokenPrivileges(hToken, FALSE, &tkp, 0, (PTOKEN_PRIVILEGES)NULL, 0);
//
//	if (GetLastError() != ERROR_SUCCESS)
//	{
//		CloseHandle(hToken);
//		return FALSE;
//	}
//
//	//DWORD uFlags = EWX_SHUTDOWN | EWX_FORCE; // 关机
//	//DWORD uFlags = EWX_LOGOFF | EWX_FORCE; // 注销
//	//DWORD uFlags = EWX_REBOOT | EWX_FORCE; // 重启
//	DWORD uFlags = EWX_SHUTDOWN | EWX_FORCE; // 关机
//	if (!ExitWindowsEx(uFlags,
//		SHTDN_REASON_MAJOR_OPERATINGSYSTEM |
//		SHTDN_REASON_MINOR_UPGRADE |
//		SHTDN_REASON_FLAG_PLANNED))
//	{
//		CloseHandle(hToken);
//		return FALSE;
//	}
//
//	// 关闭成功
//	return TRUE;
//}

bool LoginForm::OnClicked(ui::EventArgs* arg)
{
	if (arg->pSender == btn_qrcode_)
	{
		if (SysCfg::getInstance()->get_device_ip().empty())
		{
			sidequest::Toast::ShowToast(L"not found valid device net!", 5000, GetHWND());
			return true;
		}

		if (hbox_qrcode->IsVisible() || !m_ws_connect_complete) {
			hbox_qrcode->SetVisible(false);
		}
		else {
			ShowQrCode();
		}
	}
	else if (arg->pSender == btn_forget_) {
		netfish::ForgetPasswdBoxShow(GetHWND(),
			StringToWString(BeanAuth::getInstance()->get_member_code()),
			StringToWString(BeanAuth::getInstance()->get_verify_code()),
			et_user_id->GetText(),
			L"find password");
	}

	return true;
}

LRESULT LoginForm::OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	bHandled = FALSE;

	switch (wParam)
	{
	case VK_RETURN:                        // 回车建 
	{
		int errCode = 0;

		bHandled = TRUE;
		if (!et_user_id->GetText().empty() &&
			!et_user_pwd->GetText().empty() &&
			!SysCfg::getInstance()->get_device_ip().empty())
		{
			std::string id = WString2String(et_user_id->GetText());
			std::string pwd = WString2String(et_user_pwd->GetText());
			std::string store_id = std::to_string(SysCfg::getInstance()->get_store_id());
			std::string msg;

			Json::Value root;
			root["memberCode"] = id;
			root["pwd"] = pwd;
			root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
			root["storeId"] = store_id;
			root["bookingCode"] = SysCfg::getInstance()->get_booking_code();

			std::string param = root.toStyledString();
			std::string out = netfish::SdkCall::getInstance()->authentication(param, &errCode);
			//QLOG_APP(L"login resp:{0}") << out;
			//QLOG_APP(L"login field:{0}") << BeanAuth::getInstance()->get_login_field();
			if (errCode == 0) {
				if (BeanAuth::getInstance()->build(out) == 0) {
					if ((BeanAuth::getInstance()->get_retcode() == 200) || (BeanAuth::getInstance()->get_retcode() == 10) || (BeanAuth::getInstance()->get_retcode() == 301)) {
						if (BeanAuth::getInstance()->get_member_login_status() == 1) {
							if (count_timer_.HasUsed())
								count_timer_.Cancel();


							if (BeanAuth::getInstance()->get_retcode() == 301) {
								SysCfg::getInstance()->set_new_passwd_box_flag(1);
							}

							//save membercode to file
							//std::wstring tmpFile = ui::GlobalManager::GetResourcePath() + L"sidequest\\tmp.txt";
							//std::string strTmpFile = WString2String(tmpFile);

							std::string strTmpFile = SysCfg::getInstance()->get_tmp_dir() + "tmp.txt";

							FILE* tmpFd = fopen(strTmpFile.c_str(), "w");
							if (tmpFd)
							{
								fwrite(BeanAuth::getInstance()->get_member_code().c_str(), 1, strlen(BeanAuth::getInstance()->get_member_code().c_str()), tmpFd);
								fflush(tmpFd);
								fclose(tmpFd);
							}

							Sleep(1000);
							if (m_login_over == false) {
								PrepareJumpToHome();
							}

							m_login_over = true;
							m_jump_home = false;

							Close(1);
						}
					}
					else {
						if (BeanAuth::getInstance()->get_retcode() == 7) {
							netfish::PasswdBoxShow(GetHWND(),
								StringToWString(BeanAuth::getInstance()->get_member_code()),
								StringToWString(BeanAuth::getInstance()->get_verify_code()),
								L"Please reset your password or ask admin for help!");
						}
						else {
							if (BeanAuth::getInstance()->get_retcode() == 3) {
								PlayWav(0);
							}
							sidequest::Toast::ShowToast(StringToWString(BeanAuth::getInstance()->get_retmsg()), 3000, GetHWND());
						}
					}
				}
				else {
					sidequest::Toast::ShowToast(L"server response exception.", 3000, GetHWND());
				}
			}
			else {
				sidequest::Toast::ShowToast(L"access server exception.", 3000, GetHWND());
			}
		}
		else
		{
			if (et_user_id->GetText().empty())
			{
				sidequest::Toast::ShowToast(L"Please enter your login credentials", 5000, GetHWND());
			}
			else if (et_user_pwd->GetText().empty())
			{
				sidequest::Toast::ShowToast(L"Please enter your login credentials", 5000, GetHWND());
			}
			else if (SysCfg::getInstance()->get_device_ip().empty())
			{
				sidequest::Toast::ShowToast(L"not found valid device net!", 5000, GetHWND());
			}
		}

		break;
	}
	case VK_ESCAPE: {
		//退出
#ifdef TEST_MODE
		if (count_timer_.HasUsed())
			count_timer_.Cancel();
		m_login_over = true;
		m_esc_quit = true;
		Close(1);
#endif
		break;
	}
	default:
		break;
	}

	return FALSE;
}

void LoginForm::OnWebsocketResponse(const std::string& message)
{
	if (BeanAuth::getInstance()->build(message) == 0) {
		if (BeanAuth::getInstance()->get_retcode() == 200) {
			if (BeanAuth::getInstance()->get_member_login_status() == 1 && m_login_over == false) {

				//发送响应
				if (web_socket_ && (web_socket_->getReadyState() != easywsclient::WebSocket::CLOSED)) {

					if (count_timer_.HasUsed())
						count_timer_.Cancel();

					Json::Value root;
					root["ip"] = SysCfg::getInstance()->get_device_ip();
					root["sid"] = std::to_string(SysCfg::getInstance()->get_store_id());
					root["timestamp"] = std::to_string(GetCurrentTick());
					root["memberid"] = BeanAuth::getInstance()->get_member_id();
					std::string param = root.toStyledString();
					m_mutex.lock();
					web_socket_->send(param);
					m_mutex.unlock();
					//QLOG_APP(L"websocket send:{0}") << param;
					m_jump_home = true;
					m_login_over = true;
					//save membercode to file
					//std::wstring tmpFile = ui::GlobalManager::GetResourcePath() + L"sidequest\\tmp.txt";
					//std::string strTmpFile = WString2String(tmpFile);

					std::string strTmpFile = SysCfg::getInstance()->get_tmp_dir() + "tmp.txt";

					FILE* tmpFd = fopen(strTmpFile.c_str(), "w");
					if (tmpFd)
					{
						fwrite(BeanAuth::getInstance()->get_member_code().c_str(), 1, strlen(BeanAuth::getInstance()->get_member_code().c_str()), tmpFd);
						fflush(tmpFd);
						fclose(tmpFd);
					}
				}
			}
		}
	}
}

void LoginForm::ConnectServer()
{
	//ip:8081/web/extra/init?sid=门店id&cip=电脑ip
	//注册
	bool loginInit = false;
	int count = 200;
	m_jump_home = false;
	m_login_over = false;

	SysCfg::getInstance()->set_book_name("");

	while (!m_login_over)
	{
		if (loginInit == false)
		{
			int errCode = 0;
			Json::Value root;
			root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
			root["storeId"] = std::to_string(SysCfg::getInstance()->get_store_id());
			std::string param = root.toStyledString();
			std::string out = netfish::SdkCall::getInstance()->login_init(param, &errCode);
			{
				Json::Reader reader;
				Json::Value  root;
				Json::Value  code_obj;
				Json::Value  msg_obj;
				if (reader.parse(out, root))
				{
					code_obj = root["code"];
					if (code_obj.asInt() == 200) {
						//登录成功
						loginInit = true;
						msg_obj = root["msg"];
						if (msg_obj.empty() == false) {
							string bookName = msg_obj.asString();
							SysCfg::getInstance()->set_book_name(bookName);
							StdClosure cb = [=]() {
								if (bookName.length() > 1)
								{
									et_book_name_->SetText(StringToWString(bookName));
								}
								};
							nbase::ThreadManager::PostTask(KThreadLogin, cb);
						}
					}
				}
			}
		}

		//创建长连接
		std::string websocket_url = SysCfg::getInstance()->get_websocket_url() + "?sid=" + std::to_string(SysCfg::getInstance()->get_store_id()) + "&cip=" + SysCfg::getInstance()->get_device_ip();
		//gWebSocket = WebSocket::from_url("ws://114.117.239.220:8081/websocket/5/192.168.0.10");
		if (!web_socket_)
		{
			web_socket_ = easywsclient::WebSocket::from_url(websocket_url);
			if (count-- < 0)
			{
				return;
			}
			//连上后，发送一次心跳
			if (web_socket_ && (web_socket_->getReadyState() != easywsclient::WebSocket::CLOSED)) {
				web_socket_->send("{\"cmd\":\"hello world\"}");

			}
			Sleep(1000);
			continue;
		}
		m_ws_connect_complete = true;
		//	web_socket_->dispatch(nbase::Bind(&LoginForm::OnWebsocketResponse, this, std::placeholders::_1));
		try {
			while ((web_socket_->getReadyState() != easywsclient::WebSocket::CLOSED) && (m_login_over == false)) {
				web_socket_->poll();
				web_socket_->dispatch(nbase::Bind(&LoginForm::OnWebsocketResponse, this, std::placeholders::_1));
				Sleep(100);
			}

			if ((web_socket_->getReadyState() != easywsclient::WebSocket::CLOSED) && m_login_over) {
				web_socket_->poll();
			}
		}
		catch (out_of_range& ex) {
			QLOG_ERR(L"An exception occured:｛0}") << ex.what();
		}


		if (m_login_over) {
			break;
		}
	}

	if (m_jump_home == true) {
		PrepareJumpToHome();
		Close(1);
	}

}

bool LoginForm::ProduceQrcode(const std::string& source_str, const std::string& out_bmp, int* width)
{
	const char* szSourceSring = source_str.data();
	unsigned int    unWidth, x, y, l, n, unWidthAdjusted, unDataBytes;
	unsigned char* pRGBData, * pSourceData, * pDestData;
	QRcode* pQRC;
	FILE* f;

	if (pQRC = QRcode_encodeString(szSourceSring, 1, QR_ECLEVEL_L, QR_MODE_8, 1))
	{
		unWidth = pQRC->width;
		unWidthAdjusted = unWidth * 8 * 3;
		if (unWidthAdjusted % 4)
			unWidthAdjusted = (unWidthAdjusted / 4 + 1) * 4;
		unDataBytes = unWidthAdjusted * unWidth * 8;
		// Allocate pixels buffer
		if (!(pRGBData = (unsigned char*)malloc(unDataBytes)))
		{
			return false;
		}
		// Preset to white
		memset(pRGBData, 0xff, unDataBytes);
		// Prepare bmp headers
		BITMAPFILEHEADER kFileHeader;
		kFileHeader.bfType = 0x4d42;  // "BM"
		kFileHeader.bfSize = sizeof(BITMAPFILEHEADER) +
			sizeof(BITMAPINFOHEADER) +
			unDataBytes;
		kFileHeader.bfReserved1 = 0;
		kFileHeader.bfReserved2 = 0;
		kFileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) +
			sizeof(BITMAPINFOHEADER);
		BITMAPINFOHEADER kInfoHeader;
		kInfoHeader.biSize = sizeof(BITMAPINFOHEADER);
		kInfoHeader.biWidth = unWidth * 8;
		kInfoHeader.biHeight = -((int)unWidth * 8);
		kInfoHeader.biPlanes = 1;
		kInfoHeader.biBitCount = 24;
		kInfoHeader.biCompression = BI_RGB;
		kInfoHeader.biSizeImage = 0;
		kInfoHeader.biXPelsPerMeter = 0;
		kInfoHeader.biYPelsPerMeter = 0;
		kInfoHeader.biClrUsed = 0;
		kInfoHeader.biClrImportant = 0;
		// Convert QrCode bits to bmp pixels
		pSourceData = pQRC->data;
		for (y = 0; y < unWidth; y++)
		{
			pDestData = pRGBData + unWidthAdjusted * y * 8;
			for (x = 0; x < unWidth; x++)
			{
				if (*pSourceData & 1)
				{
					for (l = 0; l < 8; l++)
					{
						for (n = 0; n < 8; n++)
						{
							//this is qrcode color default black
							*(pDestData + n * 3 + unWidthAdjusted * l) = 0x00;
							*(pDestData + 1 + n * 3 + unWidthAdjusted * l) = 0;
							*(pDestData + 2 + n * 3 + unWidthAdjusted * l) = 0;
						}
					}
				}
				pDestData += 3 * 8;
				pSourceData++;
			}
		}
		//回传宽度

		*width = kInfoHeader.biWidth;

		//把图片字节数据copy到字节数组中
		int dwSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + unDataBytes * sizeof(unsigned char);
		unsigned char* imgbytes = new unsigned char[dwSize] {0};
		memcpy(imgbytes, &kFileHeader, sizeof(BITMAPFILEHEADER));
		memcpy(imgbytes + sizeof(BITMAPFILEHEADER), &kInfoHeader, sizeof(BITMAPINFOHEADER));
		memcpy(imgbytes + sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER), pRGBData, sizeof(unsigned char) * unDataBytes);
		//记得释放
		delete[] imgbytes;
		// Output the bmp file
		if (!(fopen_s(&f, out_bmp.c_str(), "wb")))
		{
			fwrite(&kFileHeader, sizeof(BITMAPFILEHEADER), 1, f);
			fwrite(&kInfoHeader, sizeof(BITMAPINFOHEADER), 1, f);
			fwrite(pRGBData, sizeof(unsigned char), unDataBytes, f);
			fclose(f);
		}
		else
		{
			QLOG_ERR(L"unable to open file:{0}") << out_bmp;
			return false;
		}
		// Free data
		free(pRGBData);
		QRcode_free(pQRC);
	}
	else
	{
		printf("NULL returned");
		QLOG_ERR(L"QRcode_encodeString failed, source string:{0}") << source_str;

		return false;
	}

	return true;
}

void LoginForm::getDeviceIp() {
	char host_name[128];
	std::string ip_address;
	if (gethostname(host_name, 128) == 0)
	{
		struct hostent* host;
		host = gethostbyname(host_name);
		for (int i = 0; host != NULL && host->h_addr_list[i] != NULL; ++i)
		{
			char* ip = ::inet_ntoa(*(struct in_addr*)host->h_addr_list[i]);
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
}

void LoginForm::sgClientInit()
{
	int errCode = 0;
	std::string store_id = std::to_string(SysCfg::getInstance()->get_store_id());
	std::string msg;
	Json::Value root;
	root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
	root["storeId"] = store_id;


	std::string param = root.toStyledString();
	std::string out = netfish::SdkCall::getInstance()->sgClientInit(param, &errCode);
	if (errCode == 0) {
		Json::Reader reader;
		Json::Value  root;
		Json::Value  data_obj;
		if (reader.parse(out, root)) {
			int code = root["code"].asInt();
			string msg = root["msg"].asString();
			data_obj = root["data"];
			if (code == 200) {
				int bookStatus = data_obj["bookingStatus"].asInt();
				if (bookStatus == 1) {
					string bookCode = data_obj["bookingCode"].asString();
					string bookmsg = data_obj["msg"].asString();
					netfish::BookingTipsBoxShow(GetHWND(),
						StringToWString(bookCode),
						StringToWString(bookmsg));
				}

			}
		}
	}
	else {
		nim_comp::Toast::ShowToast(L"init failed..", 3000, GetHWND());
	}
}


//关机倒计时
void LoginForm::LoginCountDown()
{
	if ((m_count_down * m_timems_delay) / 1000 == 300) {
		StdClosure cb1 = [=]() {
			ShutDownEx(PC_PowerOff);
			};
		Post2Login(cb1);
	}
	if (SysCfg::getInstance()->get_device_ip().empty())
	{
		getDeviceIp();
	}

	StdClosure cb = [=]() {
		if ((m_count_down++ * m_timems_delay) / 1000 >= SysCfg::getInstance()->get_count_down())
		{
			count_timer_.Cancel();
#ifdef TEST_MODE
			//ShutDown();
#else
			ShutDown(PC_PowerOff);

#endif
		}
		else
		{
			int left_sec = SysCfg::getInstance()->get_count_down() - m_count_down;
			int minute = left_sec / 60;
			int second = left_sec % 60;

			if (minute < 0) minute = 0;
			if (second < 0) second = 0;

			std::wstring title = nbase::StringPrintf(L"Login Countdown %02d:%02d", minute, second);


			lb_count_down->SetText(title);

			DWORD nPid = 0;
			nPid = getProcessId(L"BarClientView.exe");
			if (nPid > 0)
			{
				HWND hwnd = GetWindowHwndByPID(nPid);
				if (hwnd)
				{
					::PostMessage(hwnd, WM_CLOSE, 0, 0);
				}
			}

			//websocket发送保活
		/*	m_mutex.lock();
			if (web_socket_ && (web_socket_->getReadyState() != easywsclient::WebSocket::CLOSED)) {
				if (m_count_down % 30 == 0) {
					web_socket_->send("{\"cmd\":\"hello world\"}");
				}
			}
			m_mutex.unlock();*/
			//fix：先屏蔽掉这一句
			//SetWindowPos(GetHWND(), HWND_TOPMOST, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), SWP_SHOWWINDOW);
		}
		};
	Post2UI(cb);

	//post to ui show left time
}

void LoginForm::StartTask()
{
	count_timer_.Cancel();

	StdClosure task = nbase::Bind(&LoginForm::LoginCountDown, this);
	nbase::ThreadManager::PostRepeatedTask(KThreadLogin, count_timer_.ToWeakCallback(task), nbase::TimeDelta::FromMilliseconds(m_timems_delay));

	if (SysCfg::getInstance()->get_ws_enable() == 1) {
		task = nbase::Bind(&LoginForm::ConnectServer, this);
		nbase::ThreadManager::PostTask(kThreadHeart, task);
	}


}

void LoginForm::PrepareJumpToHome()
{
	StdClosure cb = [=]() {

		MainForm* mainform = new MainForm(L"SideQuest", L"sidequest", L"mainform.xml");
		mainform->CreateForm(true);
		};
	Post2UI(cb);
}

DWORD LoginForm::getProcessId(LPCTSTR lpProcessName)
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

///< 枚举窗口回调函数
BOOL CALLBACK LoginForm::EnumWindowsProc(HWND hwnd, LPARAM lParam)
{
	EnumWindowsArg* pArg = (EnumWindowsArg*)lParam;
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

HWND LoginForm::GetWindowHwndByPID(DWORD dwProcessID)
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
