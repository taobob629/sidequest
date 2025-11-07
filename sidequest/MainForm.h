#pragma once
#include "TrayIcon.h"

const bool gEnableOffsetRender = true;

class MainForm :public std::conditional<gEnableOffsetRender, ui::WindowImplBase, nim_comp::ShadowWndBase>::type
{
public:
	MainForm(const std::wstring& class_name, const std::wstring& theme_directory, const std::wstring& layout_xml);
	~MainForm();

	/**
	* 一下三个接口是必须要覆写的接口，父类会调用这三个接口来构建窗口
	* GetSkinFolder		接口设置你要绘制的窗口皮肤资源路径
	* GetSkinFile			接口设置你要绘制的窗口的 xml 描述文件
	* GetWindowClassName	接口设置窗口唯一的类名称
	*/
	virtual std::wstring GetSkinFolder() override;
	virtual std::wstring GetSkinFile() override;
	virtual std::wstring GetWindowClassName() const override;
	virtual LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) override;

	virtual LRESULT OnNcCalcSize(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	virtual LRESULT MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	virtual ui::Control* CreateControl(const std::wstring& pstrClass) override;
	virtual LRESULT OnNcHitTest(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnLButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

	/**
	* 收到 WM_CREATE 消息时该函数会被调用，通常做一些控件初始化的操作
	*/
	virtual void InitWindow() override;

	/**
	* 收到 WM_CLOSE 消息时该函数会被调用
	*/
	virtual LRESULT OnClose(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

	virtual LRESULT OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

public:
	void CreateForm(bool hide);

private:
	void ScreenToClientEx(POINT &pt);

	bool OnClicked(ui::EventArgs* arg);

	void OneSecondTimer();

	void HeartTimer();

	void ProcPostTimer();

	void StartTimerTask();

	void StopTimerTask();

	void JumpToLoginForm();

	void OnTopUp();

	void OnCheckOut(checkout::MsgBoxRet ret);

	void UpdateMemberInfo(float balance, int free_duration);

	std::string BuildHeartBeatParam();


private:
	int CppFunctionCall(const std::string&params, nim_comp::ReportResultFunction callback);
	void CppOpenFileCall(const std::string&params, nim_comp::ReportResultFunction callback);
	LPCWSTR MainForm::string2LPCWSTR(std::string stdstr);
	LPWSTR STDString2LPCWCH(const std::string strcs);
	void ShowMessage(const std::string&params, nim_comp::ReportResultFunction callback);
	bool OnMenuCommand(CefRefPtr<CefContextMenuParams> params, int command_id, CefContextMenuHandler::EventFlags event_flags);
	void OnTitleChange(const std::wstring& title);
	void OnUrlChange(const std::wstring& url);
	bool OnLinkClick(const std::wstring& url);
	CefRequestHandler::ReturnValue OnBeforeNavigate(CefRefPtr<CefRequest> request, bool is_redirect);
	void OnLoadingStateChange(bool isLoading, bool canGoBack, bool canGoForward);
	void OnLoadStart();
	void OnLoadEnd(int httpStatusCode);
	void OnLoadError(CefLoadHandler::ErrorCode errorCode, const CefString& errorText, const CefString& failedUrl);
	void OnAfterCreated(CefRefPtr<CefBrowser> browser);
	void OnBeforeClose(CefRefPtr<CefBrowser> browser);
	void OnBeforeContextMenu(CefRefPtr<CefContextMenuParams> params, CefRefPtr<CefMenuModel> model);
	void ShowDevView();
	void OnDevToolVisibleChange(bool visible);

private:
	std::wstring class_name_;
	std::wstring theme_directory_;
	std::wstring layout_xml_;

	//cef control
	nim_comp::CefControlBase* cef_control_;
	nim_comp::CefControlBase* cef_control_dev_;

	ui::VBox *       vbox_cef;
	//任务

	LoginForm*          m_LoginForm;
	CTrayIcon m_TrayIcon;

	//心跳定时器
	nbase::WeakCallbackFlag heart_timer_;

	int               m_failure_count;
	long              m_heart_duration;
	int               m_heart_failure_threshold;

	//定时推送进程
	nbase::WeakCallbackFlag proc_post_timer_;
	long              m_proc_duration;

	// 1s的定时器
	long              m_sec_count;
	nbase::WeakCallbackFlag one_second_timer;

	bool  m_force_heartbeat;
	bool  m_force_play_advert;

	//广告定时器
	nbase::WeakCallbackFlag advert_timer_;
	long              m_advert_duration;
	int               m_advert_play_index;
	std::wstring      m_http_link;
	long              m_login_time;
	// level 映射

	// reward
	std::vector<RewardTask> m_reward_Tasks;

	//窗口拖动
	POINT point_off_;
	BOOL  m_wnd_moving;
	int   m_screen_width;
	int   m_screen_height;
	int   m_client_width;
	int   m_client_height;

	//后台logout 标记
	bool  m_logout_flag;

	string m_notify_msg;

	bool m_play_300_done;
	bool m_play_600_done;
	bool m_play_900_done;
	bool m_play_1800_done;

	bool m_hide;

};
