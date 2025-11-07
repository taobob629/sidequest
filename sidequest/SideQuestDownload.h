#pragma once
namespace netfish {


	void ShowSideQuestDownloadBox(HWND hwnd,const std::wstring &title = L"STRING_TIPS", bool title_is_id = true);

	class SideQuestDownloadBox : public ui::WindowImplBase
	{
	public:
		friend void ShowSideQuestDownloadBox(HWND hwnd,	const std::wstring &title, bool title_is_id );
	public:
		SideQuestDownloadBox();
		virtual ~SideQuestDownloadBox();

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

		void Show(HWND hwnd);

		void EndMsgBox();
	public:
		static const LPCTSTR kClassName;
	private:
		ui::Label*		title_;
	};

}