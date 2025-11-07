#include "stdafx.h"

const std::wstring ProductForm::kClassName = L"CEF_PRODUCT_PAGE";

ProductForm::ProductForm()
{
}

ProductForm::~ProductForm()
{
}

std::wstring ProductForm::GetSkinFolder()
{
	return L"netfish";
}

std::wstring ProductForm::GetSkinFile()
{
	return L"cef.xml";
}

std::wstring ProductForm::GetWindowClassName() const
{
	return kClassName;
}

ui::Control* ProductForm::CreateControl(const std::wstring& pstrClass)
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

void ProductForm::InitWindow()
{
	// 监听鼠标单击事件
	m_pRoot->AttachBubbledEvent(ui::kEventClick, nbase::Bind(&ProductForm::OnClicked, this, std::placeholders::_1));

	// 从 XML 中查找指定控件
	cef_control_ = dynamic_cast<nim_comp::CefControlBase*>(FindControl(L"cef_control"));
	
	// 监听页面加载完毕通知
	cef_control_->AttachLoadEnd(nbase::Bind(&ProductForm::OnLoadEnd, this, std::placeholders::_1));

	//监听右键
	cef_control_->AttachBeforeContextMenu(nbase::Bind(&ProductForm::OnBeforeContextMenu, this, std::placeholders::_1, std::placeholders::_2));


	// 加载皮肤目录下的 html 文件
	//cef_control_->LoadURL(nbase::win32::GetCurrentModuleDirectory() + L"resources\\themes\\default\\cef\\cef.html");
	cef_control_->LoadURL(L"http://114.117.196.149/admin/shop-mall/index");

	cef_control_->SetFocus();

}

LRESULT ProductForm::OnClose(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	//nim_comp::CefManager::GetInstance()->PostQuitMessage(0L);
	return __super::OnClose(uMsg, wParam, lParam, bHandled);
}

bool ProductForm::OnClicked(ui::EventArgs* msg)
{
	std::wstring name = msg->pSender->GetName();

	if (name == L"closebtn")
	{
	}
	else if (name == L"btn_back")
	{
		cef_control_->GoBack();
	}
	else if (name == L"btn_forward")
	{
		cef_control_->GoForward();
	}
	else if (name == L"btn_refresh")
	{
		cef_control_->Refresh();
	}

	return true;
}



void ProductForm::OnLoadEnd(int httpStatusCode)
{
	/*FindControl(L"btn_back")->SetEnabled(cef_control_->CanGoBack());
	FindControl(L"btn_forward")->SetEnabled(cef_control_->CanGoForward());*/

	// 注册一个方法提供前端调用
	/*cef_control_->RegisterCppFunc(L"ShowMessageBox", ToWeakCallback([this](const std::string& params, nim_comp::ReportResultFunction callback) {
		nim_comp::Toast::ShowToast(nbase::UTF8ToUTF16(params), 3000, GetHWND());
		callback(false, R"({ "message": "Success." })");
	}));*/
}

void ProductForm::OnBeforeContextMenu(CefRefPtr<CefContextMenuParams> params, CefRefPtr<CefMenuModel> model)
{
	model->Clear();
}

