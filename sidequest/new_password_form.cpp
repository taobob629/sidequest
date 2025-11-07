#include "stdafx.h"

namespace netfish {

	using namespace ui;

	void NewPasswdBoxShow(HWND hwnd, const std::wstring& memberCode,
		const std::wstring& title, bool title_is_id)
	{
		NewPasswdBox* msgbox = new NewPasswdBox;
		HWND hWnd = msgbox->Create(hwnd, L"", WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, 0);
		if (hWnd == NULL)
			return;
		MutiLanSupport* multilan = MutiLanSupport::GetInstance();
		//msgbox->SetTitle(title_is_id ? multilan->GetStringViaID(title) : title);
		msgbox->SetMemberCode(memberCode);
		msgbox->Show(hwnd);
	}

	const LPCTSTR NewPasswdBox::kClassName = L"NewPasswdBoxShow";

	NewPasswdBox::NewPasswdBox()
	{
	}

	NewPasswdBox::~NewPasswdBox()
	{
	}

	std::wstring NewPasswdBox::GetSkinFolder()
	{
		return L"sidequest";
	}

	std::wstring NewPasswdBox::GetSkinFile()
	{
		return L"new_password_form.xml";
	}

	std::wstring NewPasswdBox::GetZIPFileName() const
	{
		return (L"msgbox.zip");
	}

	std::wstring NewPasswdBox::GetWindowClassName() const
	{
		return kClassName;
	}

	std::wstring NewPasswdBox::GetWindowId() const
	{
		return kClassName;
	}

	UINT NewPasswdBox::GetClassStyle() const
	{
		return (UI_CLASSSTYLE_FRAME | CS_DBLCLKS);
	}

	LRESULT NewPasswdBox::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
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

	void NewPasswdBox::OnEsc(BOOL& bHandled)
	{
		bHandled = TRUE;
		EndMsgBox(MB_NO);
	}
	void NewPasswdBox::Close(UINT nRet)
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

	void NewPasswdBox::InitWindow()
	{
		m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&NewPasswdBox::OnClicked, this, std::placeholders::_1));

		title_ = (Label*)FindControl(L"title");
		new_pwd_ = (RichEdit*)FindControl(L"new_pwd");
		new_pwd_repeat_ = (RichEdit*)FindControl(L"new_pwd_repeat");

		btn_yes_ = (Button*)FindControl(L"btn_yes");
		btn_no_ = (Button*)FindControl(L"btn_no");
	}

	void NewPasswdBox::SetMemberCode(const std::wstring& memberCode)
	{
		m_member_code = memberCode;
	}


	bool NewPasswdBox::OnClicked(ui::EventArgs* msg)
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
		
		return true;
	}

	void NewPasswdBox::SetTitle(const std::wstring& str)
	{
		title_->SetText(str);
	}

	void NewPasswdBox::SetButton(const std::wstring& yes, const std::wstring& no)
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

	void NewPasswdBox::Show(HWND hwnd)
	{

		::EnableWindow(hwnd, FALSE);
		CenterWindow();
		ShowWindow(true);
	}

	void NewPasswdBox::EndMsgBox(PwdBoxRet ret)
	{

		this->Close(0);
	}


	int NewPasswdBox::SendPwdUpdate()
	{
		int errCode = 0;

		if (new_pwd_repeat_->GetText() != new_pwd_->GetText())
		{
			nim_comp::Toast::ShowToast(L"please check password .", 3000, GetHWND());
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