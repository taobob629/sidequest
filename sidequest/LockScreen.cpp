#include "stdafx.h"

LockScreen::LockScreen(const std::wstring& class_name, const std::wstring& theme_directory, const std::wstring& layout_xml)
	: class_name_(class_name)
	, theme_directory_(theme_directory)
	, layout_xml_(layout_xml)
{

}


LockScreen::~LockScreen()
{
}

std::wstring LockScreen::GetSkinFolder()
{
	return theme_directory_;
}

std::wstring LockScreen::GetSkinFile()
{
	return layout_xml_;
}

std::wstring LockScreen::GetWindowClassName() const
{
	return class_name_;
}

void LockScreen::InitWindow()
{
	//m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&LockScreen::OnClicked, this, std::placeholders::_1));
	et_lock_pwd_ = dynamic_cast<ui::RichEdit*>(FindControl(L"lock_pwd"));
}

LRESULT LockScreen::OnClose(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	//PostQuitMessage(0L);
	return __super::OnClose(uMsg, wParam, lParam, bHandled);
}

void LockScreen::ShowCustomWindow(const std::wstring& class_name, const std::wstring& theme_directory, const std::wstring& layout_xml)
{
	LockScreen* window = new LockScreen(class_name, theme_directory, layout_xml);
	window->Create(NULL, class_name.c_str(), UI_WNDSTYLE_FRAME, WS_EX_STATICEDGE | WS_EX_APPWINDOW, 0);

	window->CenterWindow();
	window->ShowWindow();
	//full screen
	SetWindowLong(window->GetHWND(), GWL_STYLE, WS_VISIBLE | WS_CHILD | WS_POPUP);
	SetWindowPos(window->GetHWND(), HWND_TOPMOST, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), SWP_SHOWWINDOW);
	SetForegroundWindow(window->GetHWND());
}


LRESULT LockScreen::OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	bHandled = FALSE;

	switch (wParam)
	{
	case VK_RETURN: {
		bHandled = TRUE;

		//比较一下临时密码
		string pwd = WString2String(et_lock_pwd_->GetText());
		if (stricmp(pwd.c_str(), netfish::SysCfg::getInstance()->get_lock_pwd().c_str()) == 0) {
			Close(1);
		}
		else 
		{
			nim_comp::Toast::ShowToast(L"password is wrong", 50000, GetHWND());
		}
		break;
	}
	default:
		break;
	}

	return FALSE;
}


