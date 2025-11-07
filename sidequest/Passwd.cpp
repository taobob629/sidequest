#include "stdafx.h"

namespace netfish {

	using namespace ui;

	void PasswdBoxShow(HWND hwnd, const std::wstring& memberCode, const std::wstring& verifyCode,
		const std::wstring& title, bool title_is_id)
	{
		PasswdBox* msgbox = new PasswdBox;
		HWND hWnd = msgbox->Create(hwnd, L"", WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, 0);
		if (hWnd == NULL)
			return;
		MutiLanSupport* multilan = MutiLanSupport::GetInstance();
		msgbox->SetTitle(title_is_id ? multilan->GetStringViaID(title) : title);
		msgbox->SetMemberCode(memberCode);
		msgbox->CenterWindow();
		msgbox->Show(hwnd);
	}

	const LPCTSTR PasswdBox::kClassName = L"PasswdBoxShow";

	PasswdBox::PasswdBox()
	{
		m_count_down = 0;
		m_time_delay_ms = 1000;
	}

	PasswdBox::~PasswdBox()
	{
	}

	std::wstring PasswdBox::GetSkinFolder()
	{
		return L"netfish";
	}

	std::wstring PasswdBox::GetSkinFile()
	{
		return L"password.xml";
	}

	std::wstring PasswdBox::GetZIPFileName() const
	{
		return (L"msgbox.zip");
	}

	std::wstring PasswdBox::GetWindowClassName() const
	{
		return kClassName;
	}

	std::wstring PasswdBox::GetWindowId() const
	{
		return kClassName;
	}

	UINT PasswdBox::GetClassStyle() const
	{
		return (UI_CLASSSTYLE_FRAME | CS_DBLCLKS);
	}

	LRESULT PasswdBox::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		//if(uMsg == WM_DESTROY)
		//{
		//	HWND hWndParent = GetWindowOwner(m_hWnd);
		//	if(hWndParent)
		//	{
		//		::EnableWindow(hWndParent, TRUE);
		//		::SetForegroundWindow(hWndParent);
		//		::SetFocus(hWndParent);
		//	}
		//}
		return __super::HandleMessage(uMsg, wParam, lParam);
	}

	void PasswdBox::OnEsc(BOOL& bHandled)
	{
		bHandled = TRUE;
		EndMsgBox(MB_NO);
	}
	void PasswdBox::Close(UINT nRet)
	{
		// 提示框关闭之前先Enable父窗口，防止父窗口隐到后面去。
		HWND hWndParent = GetWindowOwner(m_hWnd);
		if (hWndParent)
		{
			::EnableWindow(hWndParent, TRUE);
			::SetFocus(hWndParent);
		}

		__super::Close(nRet);
	}

	void PasswdBox::InitWindow()
	{
		m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&PasswdBox::OnClicked, this, std::placeholders::_1));

		title_ = (Label*)FindControl(L"title");
		new_pwd_ = (RichEdit*)FindControl(L"new_pwd");
		new_pwd_repeat_ = (RichEdit*)FindControl(L"new_pwd_repeat");
		verify_code_ = (RichEdit*)FindControl(L"verify_code");
		btn_send_ = (Button*)FindControl(L"btn_send");
		btn_yes_ = (Button*)FindControl(L"btn_yes");
		btn_no_ = (Button*)FindControl(L"btn_no");
	}

	void PasswdBox::SetMemberCode(const std::wstring& memberCode)
	{
		m_member_code = memberCode;
	}
	
	void PasswdBox::SetVerifyCode(const std::wstring& verifyCode)
	{
		m_verify_code = verifyCode;
	}

	bool PasswdBox::OnClicked(ui::EventArgs* msg)
	{
		std::wstring name = msg->pSender->GetName();
		if (name == L"btn_yes")
		{
			if (SendPwdUpdate() == 0) {
				EndMsgBox(MB_YES);
			}
		}
		else if (name == L"btn_no")
		{
			EndMsgBox(MB_NO);
		}
		else if (name == L"btn_send")
		{
			//启动60s倒计时
			count_timer_.Cancel();
			StdClosure task = nbase::Bind(&PasswdBox::CountDown, this);
			nbase::ThreadManager::PostRepeatedTask(kThreadUI, count_timer_.ToWeakCallback(task), nbase::TimeDelta::FromMilliseconds(m_time_delay_ms));

			//发送验证码
			SendVerifyCode();
			//disable 控件
			btn_send_->SetEnabled(false);
		}

		return true;
	}

	void PasswdBox::SetTitle(const std::wstring& str)
	{
		title_->SetText(str);
	}

	void PasswdBox::SetButton(const std::wstring& yes, const std::wstring& no)
	{
		if (!yes.empty())
		{
			btn_yes_->SetText(yes);
			btn_yes_->SetVisible(true);
			btn_yes_->SetFocus();
		}
		else
		{
			btn_yes_->SetVisible(false);
		}

		if (!no.empty())
		{
			btn_no_->SetText(no);
			btn_no_->SetVisible(true);
			if (yes.empty())
				btn_no_->SetFocus();
		}
		else
		{
			btn_no_->SetVisible(false);
		}
	}

	void PasswdBox::Show(HWND hwnd)
	{

		::EnableWindow(hwnd, FALSE);
		CenterWindow();
		ShowWindow(true);
	}

	void PasswdBox::EndMsgBox(PwdBoxRet ret)
	{
		count_timer_.Cancel();

		this->Close(0);
	}

	void PasswdBox::CountDown()
	{
		StdClosure cb = [=]() {
			if (m_count_down++  > 60)
			{
				count_timer_.Cancel();
				btn_send_->SetEnabled(true);
				btn_send_->SetText(L"send");
				m_count_down = 0;

			}
			else
			{
				int left_sec = 60 - m_count_down;
				if (left_sec < 0) {
					left_sec = 0;
				}
				std::string str_left_time = nbase::StringPrintf("%d", left_sec);
				btn_send_->SetText(StringToWString(str_left_time));

			}
		};
		Post2UI(cb);
	}

	void PasswdBox::SendVerifyCode()
	{
		int errCode = 0;
		std::string membercode = WString2String(m_member_code);
		std::string store_id = std::to_string(SysCfg::getInstance()->get_store_id());

		Json::Value root;
		root["memberCode"] = membercode;
		root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
		root["storeId"] = store_id;

		std::string param = root.toStyledString();
		std::string out = netfish::SdkCall::getInstance()->resentmail(param, &errCode);
		if (errCode != 0) {
			nim_comp::Toast::ShowToast(L"access server exception.", 3000, GetHWND());
		}
		else {
			Json::Reader reader;
			Json::Value  root;
			Json::Value  data_obj;
			if (reader.parse(out, root)) {
				int code = root["code"].asInt();
				data_obj = root["data"];

				string msg = root["msg"].asString();
				nim_comp::Toast::ShowToast(StringToWString(msg), 3000, GetHWND());
				if (code == 200) {
					m_verify_code = StringToWString(data_obj["verifyCode"].asString());
				}
			}
		}
	}

	int PasswdBox::SendPwdUpdate()
	{
		int errCode = 0;

		if (new_pwd_repeat_->GetText() != new_pwd_->GetText())
		{
			nim_comp::Toast::ShowToast(L"please check password .", 3000, GetHWND());
			return -1;
		}

		if (verify_code_->GetText() != m_verify_code)
		{
			nim_comp::Toast::ShowToast(L"wrong verify code.", 3000, GetHWND());
			return -1;
		}
		std::string membercode = WString2String(m_member_code);
		std::string pwd = WString2String(new_pwd_->GetText());
		std::string store_id = std::to_string(SysCfg::getInstance()->get_store_id());
		//std::string code = WString2String(verify_code_->GetText());

		std::string msg;

		Json::Value root;
		root["memberCode"] = membercode;
		root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
		root["storeId"] = store_id;
		root["newPwd"] = pwd;
		//root["code"] = code;


		std::string param = root.toStyledString();
		std::string out = netfish::SdkCall::getInstance()->resetpwd(param, &errCode);
		if (errCode == 0) {
			Json::Reader reader;
			Json::Value  root;
			if (reader.parse(out, root)) {
				int code = root["code"].asInt();
				string msg = root["msg"].asString();
				if (code == 200) {
					nim_comp::Toast::ShowToast(StringToWString(msg), 3000, GetHWND());
					EndMsgBox(MB_YES);
					return 0;
				}
				nim_comp::Toast::ShowToast(StringToWString(msg), 3000, GetHWND());

			}
		}
		else {
			nim_comp::Toast::ShowToast(L"access server exception.", 3000, GetHWND());
		}
		return 0;
	}

}