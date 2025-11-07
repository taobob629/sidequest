#include "stdafx.h"
#pragma once
namespace netfish {
	void ForgetPasswdBoxShow(HWND hwnd, const std::wstring& memberCode, const std::wstring& verifyCode, const std::wstring& userName,
		const std::wstring& title = L"STRING_TIPS", bool title_is_id = false);

	class ForgetPasswdBox : public ui::WindowImplBase
	{
	public:
		friend void ForgetPasswdBoxShow(HWND hwnd, const std::wstring& memberCode, const std::wstring& verifyCode, const std::wstring& userName,
			const std::wstring& title, bool title_is_id);
	public:
		ForgetPasswdBox();
		virtual ~ForgetPasswdBox();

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

		void SetContent(const std::wstring& str);

		void SetUserName(const std::wstring& username);


		void SetMemberCode(const std::wstring& memberCode);

		void SetVerifyCode(const std::wstring& verifyCode);

		void SetButton(const std::wstring& yes, const std::wstring& no);

		void Show(HWND hwnd);

		void EndMsgBox(PwdBoxRet ret);

		void CountDown();

		void SendVerifyCode();

		int SendPwdUpdate();
	public:
		static const LPCTSTR kClassName;
	private:
		nbase::WeakCallbackFlag count_timer_;
		wstring    m_member_code;
		wstring    m_verify_code;
		int       m_count_down;

		int       m_time_delay_ms;

		ui::Label* title_;
		ui::RichEdit* new_pwd_;
		ui::RichEdit* et_username;
		ui::RichEdit* verify_code_;
		ui::Button* btn_send_;

		ui::Button* btn_yes_;
		ui::Button* btn_no_;
	};

}
