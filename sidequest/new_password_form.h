#include "stdafx.h"
#pragma once
namespace netfish {
	void NewPasswdBoxShow(HWND hwnd, const std::wstring& memberCode,
		const std::wstring& title = L"STRING_TIPS", bool title_is_id = false);

	class NewPasswdBox : public ui::WindowImplBase
	{
	public:
		friend void NewPasswdBoxShow(HWND hwnd, const std::wstring& memberCode,
			const std::wstring& title, bool title_is_id);
	public:
		NewPasswdBox();
		virtual ~NewPasswdBox();

		virtual std::wstring GetSkinFolder() override;
		virtual std::wstring GetSkinFile() override;
		virtual std::wstring GetZIPFileName() const;
		virtual LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) override;
		virtual void OnEsc(BOOL& bHandled);
		virtual void Close(UINT nRet = IDOK) override;

		virtual std::wstring GetWindowClassName() const override;
		virtual std::wstring GetWindowId() const /*override*/;
		virtual UINT GetClassStyle() const override;
		virtual void InitWindow() override;
	private:
		bool OnClicked(ui::EventArgs* msg);

		void SetTitle(const std::wstring& str);

		void SetMemberCode(const std::wstring& memberCode);


		void SetButton(const std::wstring& yes, const std::wstring& no);

		void Show(HWND hwnd);

		void EndMsgBox(PwdBoxRet ret);


		int SendPwdUpdate();
	public:
		static const LPCTSTR kClassName;
	private:
		wstring    m_member_code;

		ui::Label* title_;
		ui::RichEdit* new_pwd_;
		ui::RichEdit* new_pwd_repeat_;

		ui::Button* btn_yes_;
		ui::Button* btn_no_;
	};

}
