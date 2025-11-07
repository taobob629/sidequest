#include "stdafx.h"
namespace netfish {

	using namespace ui;

	void BookingTipsBoxShow(HWND hwnd, const std::wstring& bookingCode,
		const std::wstring& title, bool title_is_id)
	{
		BookingTipsBox* msgbox = new BookingTipsBox;
		HWND hWnd = msgbox->Create(hwnd, L"", WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, 0);
		if (hWnd == NULL)
			return;
		MutiLanSupport* multilan = MutiLanSupport::GetInstance();
		msgbox->SetTitle(title_is_id ? multilan->GetStringViaID(title) : title);
		msgbox->SetBookingCode(bookingCode);

		msgbox->CenterWindow();

		msgbox->Show(hwnd);
	}

	const LPCTSTR BookingTipsBox::kClassName = L"BookingTipsBoxShow";

	BookingTipsBox::BookingTipsBox()
	{
	}

	BookingTipsBox::~BookingTipsBox()
	{
	}

	std::wstring BookingTipsBox::GetSkinFolder()
	{
		return L"sidequest";
	}

	std::wstring BookingTipsBox::GetSkinFile()
	{
		return L"booking_tips_form.xml";
	}

	std::wstring BookingTipsBox::GetZIPFileName() const
	{
		return (L"msgbox.zip");
	}

	std::wstring BookingTipsBox::GetWindowClassName() const
	{
		return kClassName;
	}

	std::wstring BookingTipsBox::GetWindowId() const
	{
		return kClassName;
	}

	UINT BookingTipsBox::GetClassStyle() const
	{
		return (UI_CLASSSTYLE_FRAME | CS_DBLCLKS);
	}

	LRESULT BookingTipsBox::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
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

	void BookingTipsBox::OnEsc(BOOL& bHandled)
	{
		bHandled = TRUE;
		EndMsgBox(MB_NO);
	}
	void BookingTipsBox::Close(UINT nRet)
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

	void BookingTipsBox::InitWindow()
	{
		m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&BookingTipsBox::OnClicked, this, std::placeholders::_1));

		title_ = (Label*)FindControl(L"title");
		et_book_code_ = (RichEdit*)FindControl(L"et_book_code");
		btn_yes_ = (Button*)FindControl(L"btn_yes");
		//btn_no_ = (Button*)FindControl(L"btn_no");
	}

	void BookingTipsBox::SetBookingCode(const std::wstring& bookCode)
	{
		m_booking_code = bookCode;
	}

	bool BookingTipsBox::OnClicked(ui::EventArgs* msg)
	{
		std::wstring name = msg->pSender->GetName();
		if (name == L"btn_yes")
		{
			/*if (SendValidateBooking() == 0) {
				EndMsgBox(MB_YES);
			}*/

			if (et_book_code_->GetText().length() == 0)
			{
				nim_comp::Toast::ShowToast(L"please input booking code .", 3000, GetHWND());
			}
			else {
				if (m_booking_code == et_book_code_->GetText()) {
					SysCfg::getInstance()->set_booking_code(WString2String(et_book_code_->GetText()));

					EndMsgBox(MB_YES);
				}
				else {
					nim_comp::Toast::ShowToast(L"wrong booking code .", 3000, GetHWND());
				}
			}
		}
		/*else if (name == L"btn_no")
		{
			EndMsgBox(MB_NO);
		}*/


		return true;
	}

	void BookingTipsBox::SetTitle(const std::wstring& str)
	{
		title_->SetText(str);
	}

	void BookingTipsBox::SetButton(const std::wstring& yes, const std::wstring& no)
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

		/*if (!no.empty())
		{
			btn_no_->SetText(no);
			btn_no_->SetVisible(true);
			if (yes.empty())
				btn_no_->SetFocus();
		}
		else
		{
			btn_no_->SetVisible(false);
		}*/
	}

	void BookingTipsBox::Show(HWND hwnd)
	{

		::EnableWindow(hwnd, FALSE);
		CenterWindow();
		ShowWindow(true);
	}

	void BookingTipsBox::EndMsgBox(PwdBoxRet ret)
	{
		this->Close(0);
	}

	int BookingTipsBox::SendValidateBooking()
	{
		int errCode = 0;

		if (et_book_code_->GetText().length() == 0)
		{
			nim_comp::Toast::ShowToast(L"please input booking code .", 3000, GetHWND());
			return -1;
		}

		std::string bookcode = WString2String(et_book_code_->GetText());
		std::string store_id = std::to_string(SysCfg::getInstance()->get_store_id());
		//std::string code = WString2String(verify_code_->GetText());

		std::string msg;

		Json::Value root;
		root["bookingCode"] = bookcode;
		root["deviceIp"] = SysCfg::getInstance()->get_device_ip();
		root["storeId"] = store_id;
		//root["code"] = code;


		std::string param = root.toStyledString();
		std::string out = netfish::SdkCall::getInstance()->resetpwd(param, &errCode);
		if (errCode == 0) {
			Json::Reader reader;
			Json::Value  root;
			if (reader.parse(out, root)) {
				int code = root["code"].asInt();
				string msg = root["msg"].asString();
				SysCfg::getInstance()->set_booking_code(bookcode);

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
