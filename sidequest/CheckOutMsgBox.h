#pragma once

namespace checkout {

	enum MsgBoxRet
	{
		MB_YES,
		MB_NO
	};

	typedef std::function<void(MsgBoxRet)> MsgboxCallback;

	void ShowMsgBox(HWND hwnd, MsgboxCallback cb, const std::wstring &level = L"",
		const std::wstring &subtotal = L"0.00",	const std::wstring &tax = L"0.00",
		const std::wstring &totalprice = L"0.00", const std::wstring &starttime = L"---",
		const std::wstring &endtime = L"---", const std::wstring &servicelength = L"0M",
		const std::wstring &accountno = L"UK1231", const std::wstring &balance = L"0.00",
		const std::wstring &yes = L"YES", const std::wstring &no = L"NO"
		);
	class MsgBox : public ui::WindowImplBase
	{
	public:
		friend void ShowMsgBox(HWND hwnd, MsgboxCallback cb, const std::wstring &level ,
			const std::wstring &subtotal, const std::wstring &tax ,
			const std::wstring &totalprice , const std::wstring &starttime,
			const std::wstring &endtime, const std::wstring &servicelength ,
			const std::wstring &accountno , const std::wstring &balance ,
			const std::wstring &yes , const std::wstring &no 
		);
	public:
		MsgBox();
		virtual ~MsgBox();

		virtual std::wstring GetSkinFolder() override;
		virtual std::wstring GetSkinFile() override;
		virtual std::wstring GetZIPFileName() const;
		virtual LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) override;
		virtual void OnEsc(BOOL &bHandled);
		virtual void Close(UINT nRet = IDOK) override;

		virtual std::wstring GetWindowClassName() const override;
		virtual std::wstring GetWindowId() const /*override*/;
		virtual UINT GetClassStyle() const override;
		virtual void InitWindow() override;
	private:
		bool OnClicked(ui::EventArgs* msg);

		void SetTitle(const std::wstring &str);
		void SetContent(const std::wstring &str);
		void SetButton(const std::wstring &yes, const std::wstring &no);
		void Show(HWND hwnd, MsgboxCallback cb);

		void SetLevel(const wstring &ico);
		void SetSubTotal(const wstring &subtotal);
		void SetTax(const wstring &tax);
		void SetTotalPrice(const wstring &totalprice);
		void SetStartTime(const wstring &starttime);
		void SetEndTime(const wstring &endtime);
		void SetServiceLength(const wstring &servicelength);
		void SetAccountNo(const wstring &accountno);
		void SetBalance(const wstring &balance);

		void EndMsgBox(MsgBoxRet ret);
	public:
		static const LPCTSTR kClassName;
	private:
		ui::Label*		subtotal_;
		ui::Label*	    tax_;
		ui::Label*		total_price_;
		ui::Label*		start_time_;
		ui::Label*		end_time_;
		ui::Label*		service_length_;
		ui::Label*		account_no_;
		ui::Label*		balance_;

		ui::Button*		btn_no_;
		ui::Button*		btn_yes_;
		ui::Button*		btn_close_;

		ui::Label*		user_level_;


		MsgboxCallback	 msgbox_callback_;
	};

}

