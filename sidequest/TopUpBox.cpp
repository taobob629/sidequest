#include "stdafx.h"
#include "TopUpBox.h"

namespace netfish {

	using namespace ui;

	void ShowTopUpBox(HWND hwnd, TopUpCallback cb,
		const std::wstring &content, bool content_is_id,
		const std::wstring &title, bool title_is_id,
		const std::wstring &yes, bool btn_yes_is_id,
		const std::wstring &no, bool btn_no_is_id)
	{
		TopUpBox* msgbox = new TopUpBox;
		HWND hWnd = msgbox->Create(hwnd, L"", WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, 0);
		if (hWnd == NULL)
			return;
		MutiLanSupport *multilan = MutiLanSupport::GetInstance();
		msgbox->SetTitle(title_is_id ? multilan->GetStringViaID(title) : title);
		msgbox->Show(hwnd, cb);
	}

	const LPCTSTR TopUpBox::kClassName = L"TopUpBox";

	TopUpBox::TopUpBox()
	{
	}

	TopUpBox::~TopUpBox()
	{
	}

	std::wstring TopUpBox::GetSkinFolder()
	{
		return L"netfish";
	}

	std::wstring TopUpBox::GetSkinFile()
	{
		return L"topup.xml";
	}

	std::wstring TopUpBox::GetZIPFileName() const
	{
		return (L"topup.zip");
	}

	std::wstring TopUpBox::GetWindowClassName() const
	{
		return kClassName;
	}

	std::wstring TopUpBox::GetWindowId() const
	{
		return kClassName;
	}

	UINT TopUpBox::GetClassStyle() const
	{
		return (UI_CLASSSTYLE_FRAME | CS_DBLCLKS);
	}

	LRESULT TopUpBox::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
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

	void TopUpBox::OnEsc(BOOL &bHandled)
	{
		bHandled = TRUE;
		EndMsgBox(MB_NO);
	}
	void TopUpBox::Close(UINT nRet)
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

	void TopUpBox::InitWindow()
	{
		m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&TopUpBox::OnClicked, this, std::placeholders::_1));

		title_ = (Label*)FindControl(L"title");
		lock_pwd_ = (RichEdit*)FindControl(L"lockpwd");
		btn_yes_ = (Button*)FindControl(L"btn_yes");
		btn_no_ = (Button*)FindControl(L"btn_no");
	}

	bool TopUpBox::OnClicked(ui::EventArgs* msg)
	{
		std::wstring name = msg->pSender->GetName();
		if (name == L"btn_yes")
		{
			EndMsgBox(MB_YES);
		}
		else if (name == L"btn_no")
		{
			EndMsgBox(MB_NO);
		}
		else if (name == L"closebtn")
		{
			EndMsgBox(MB_NO);
		}
		return true;
	}

	void TopUpBox::SetTitle(const std::wstring &str)
	{
		title_->SetText(str);
	}

	void TopUpBox::SetContent(const std::wstring &str)
	{
		lock_pwd_->SetText(str);

		int width = lock_pwd_->GetFixedWidth();

		ui::CSize sz = lock_pwd_->GetNaturalSize(width, 0);
		lock_pwd_->SetFixedHeight(sz.cy, false);
	}

	void TopUpBox::SetButton(const std::wstring &yes, const std::wstring &no)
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

	void TopUpBox::Show(HWND hwnd, TopUpCallback cb)
	{
		msgbox_callback_ = cb;

		::EnableWindow(hwnd, FALSE);
		CenterWindow();
		ShowWindow(true);
	}

	void TopUpBox::EndMsgBox(PwdBoxRet ret)
	{
		this->Close(0);

		if (msgbox_callback_)
		{
			nbase::ThreadManager::PostTask(kThreadUI, nbase::Bind(msgbox_callback_));
		}
	}

}