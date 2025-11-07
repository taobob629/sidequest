#include "stdafx.h"

namespace checkout {

	using namespace ui;

	void ShowMsgBox(HWND hwnd, MsgboxCallback cb, const std::wstring &level,
		const std::wstring &subtotal, const std::wstring &tax,
		const std::wstring &totalprice, const std::wstring &starttime,
		const std::wstring &endtime, const std::wstring &servicelength,
		const std::wstring &accountno, const std::wstring &balance,
		const std::wstring &yes, const std::wstring &no
	)
	{
		MsgBox* msgbox = new MsgBox;
		HWND hWnd = msgbox->Create(hwnd, L"", WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, 0);
		if (hWnd == NULL)
			return;

		msgbox->SetLevel(level);
		msgbox->SetSubTotal(subtotal);
		msgbox->SetTax(tax);
		msgbox->SetTotalPrice(totalprice);
		msgbox->SetStartTime(starttime);
		msgbox->SetEndTime(endtime);
		msgbox->SetServiceLength(servicelength);
		msgbox->SetAccountNo(accountno);
		msgbox->SetBalance(balance);
		
		msgbox->SetButton(yes, no);
		msgbox->Show(hwnd, cb);

	}

	const LPCTSTR MsgBox::kClassName = L"CheckOut";

	MsgBox::MsgBox()
	{
	}

	MsgBox::~MsgBox()
	{
	}

	std::wstring MsgBox::GetSkinFolder()
	{
		return L"netfish";
	}

	std::wstring MsgBox::GetSkinFile()
	{
		return L"checkout_confirm.xml";
	}

	std::wstring MsgBox::GetZIPFileName() const
	{
		return (L"netfish.zip");
	}

	std::wstring MsgBox::GetWindowClassName() const
	{
		return kClassName;
	}

	std::wstring MsgBox::GetWindowId() const
	{
		return kClassName;
	}

	UINT MsgBox::GetClassStyle() const
	{
		return (UI_CLASSSTYLE_FRAME | CS_DBLCLKS);
	}

	LRESULT MsgBox::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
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

	void MsgBox::OnEsc(BOOL &bHandled)
	{
		bHandled = TRUE;
		EndMsgBox(MB_NO);
	}
	void MsgBox::Close(UINT nRet)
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

	void MsgBox::InitWindow()
	{
		m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&MsgBox::OnClicked, this, std::placeholders::_1));

		subtotal_ = (Label*)FindControl(L"SubtotalVal");
		tax_ = (Label*)FindControl(L"TaxVal");
		total_price_ = (Label*)FindControl(L"TotalPriceVal");
		start_time_ = (Label*)FindControl(L"StartTimeVal");
		end_time_ = (Label*)FindControl(L"EndTimeVal");
		service_length_ = (Label*)FindControl(L"ServiceLengthVal");
		account_no_ = (Label*)FindControl(L"AccountNoVal");
		balance_ = (Label*)FindControl(L"BalanceVal");

		btn_yes_ = (Button*)FindControl(L"btn_yes");
		btn_no_ = (Button*)FindControl(L"btn_no");
		btn_close_ = (Button*)FindControl(L"btn_close");
		user_level_ = (Label*)FindControl(L"user_level");
	
	}

	bool MsgBox::OnClicked(ui::EventArgs* msg)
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
		else if (name == L"btn_close")
		{
			EndMsgBox(MB_NO);
		}
		return true;
	}

	void MsgBox::SetTitle(const std::wstring &str)
	{
		//title_->SetText(str);
	}

	void MsgBox::SetContent(const std::wstring &str)
	{
		/*content_->SetText(str);

		int width = content_->GetFixedWidth();

		ui::CSize sz = content_->GetNaturalSize(width, 0);
		content_->SetFixedHeight(sz.cy, false);*/
	}


	void MsgBox::SetLevel(const wstring &ico)
	{
		user_level_->SetBkImage(ico);
	}
	void MsgBox::SetSubTotal(const wstring &subtotal)
	{
		subtotal_->SetText(subtotal);
	}
	void MsgBox::SetTax(const wstring &tax)
	{
		tax_->SetText(tax);
	}
	void MsgBox::SetTotalPrice(const wstring &totalprice)
	{
		total_price_->SetText(totalprice);
	}
	void MsgBox::SetStartTime(const wstring &starttime)
	{
		start_time_->SetText(starttime);
	}
	void MsgBox::SetEndTime(const wstring &endtime)
	{
		end_time_->SetText(endtime);
	}
	void MsgBox::SetServiceLength(const wstring &servicelength)
	{
		service_length_->SetText(servicelength);
	}
	void MsgBox::SetAccountNo(const wstring &accountno)
	{
		account_no_->SetText(accountno);
	}
	void MsgBox::SetBalance(const wstring &balance)
	{
		balance_->SetText(balance);
	}

	void MsgBox::SetButton(const std::wstring &yes, const std::wstring &no)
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

	void MsgBox::Show(HWND hwnd, MsgboxCallback cb)
	{
		msgbox_callback_ = cb;

		::EnableWindow(hwnd, FALSE);
		CenterWindow();
		ShowWindow(true);
	}

	void MsgBox::EndMsgBox(MsgBoxRet ret)
	{
		this->Close(0);

		if (msgbox_callback_)
		{
			nbase::ThreadManager::PostTask(kThreadUI, nbase::Bind(msgbox_callback_, ret));
		}
	}

}
