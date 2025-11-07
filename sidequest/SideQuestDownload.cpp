#include "stdafx.h"

namespace netfish {

	using namespace ui;

	void ShowSideQuestDownloadBox(HWND hwnd, const std::wstring &title , bool title_is_id)
	{
		SideQuestDownloadBox* msgbox = new SideQuestDownloadBox;
		HWND hWnd = msgbox->Create(hwnd, L"", WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, 0);
		if (hWnd == NULL)
			return;
		MutiLanSupport *multilan = MutiLanSupport::GetInstance();
		msgbox->SetTitle(title_is_id ? multilan->GetStringViaID(title) : title);
		msgbox->Show(hwnd);
	}

	const LPCTSTR SideQuestDownloadBox::kClassName = L"SideQuestDownload";

	SideQuestDownloadBox::SideQuestDownloadBox()
	{
	}

	SideQuestDownloadBox::~SideQuestDownloadBox()
	{
	}

	std::wstring SideQuestDownloadBox::GetSkinFolder()
	{
		return L"netfish";
	}

	std::wstring SideQuestDownloadBox::GetSkinFile()
	{
		return L"sidequest_download.xml";
	}

	std::wstring SideQuestDownloadBox::GetZIPFileName() const
	{
		return (L"sidequest_download.zip");
	}

	std::wstring SideQuestDownloadBox::GetWindowClassName() const
	{
		return kClassName;
	}

	std::wstring SideQuestDownloadBox::GetWindowId() const
	{
		return kClassName;
	}

	UINT SideQuestDownloadBox::GetClassStyle() const
	{
		return (UI_CLASSSTYLE_FRAME | CS_DBLCLKS);
	}

	LRESULT SideQuestDownloadBox::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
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

	void SideQuestDownloadBox::OnEsc(BOOL &bHandled)
	{
		bHandled = TRUE;
		EndMsgBox();
	}
	void SideQuestDownloadBox::Close(UINT nRet)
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

	void SideQuestDownloadBox::InitWindow()
	{
		m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&SideQuestDownloadBox::OnClicked, this, std::placeholders::_1));

		title_ = (Label*)FindControl(L"title");
	}

	bool SideQuestDownloadBox::OnClicked(ui::EventArgs* msg)
	{
		std::wstring name = msg->pSender->GetName();
		if (name == L"closebtn")
		{
			EndMsgBox();
		}
		return true;
	}

	void SideQuestDownloadBox::SetTitle(const std::wstring &str)
	{
		title_->SetText(str);
	}

	

	void SideQuestDownloadBox::Show(HWND hwnd)
	{
		::EnableWindow(hwnd, FALSE);
		CenterWindow();
		ShowWindow(true);
	}

	void SideQuestDownloadBox::EndMsgBox()
	{
		this->Close(0);
	}

}