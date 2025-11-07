#pragma once

enum RewardType{
	OnLineDuration = 1,
	CumulativeConsumption,
	RechargeReard,
};

const bool kEnableOffsetRender = true;

class HomePage :public std::conditional<kEnableOffsetRender, ui::WindowImplBase, nim_comp::ShadowWndBase>::type
{
public:
	HomePage(const std::wstring& class_name, const std::wstring& theme_directory, const std::wstring& layout_xml);
	~HomePage();

	/**
	* 一下三个接口是必须要覆写的接口，父类会调用这三个接口来构建窗口
	* GetSkinFolder		接口设置你要绘制的窗口皮肤资源路径
	* GetSkinFile			接口设置你要绘制的窗口的 xml 描述文件
	* GetWindowClassName	接口设置窗口唯一的类名称
	*/
	virtual std::wstring GetSkinFolder() override;
	virtual std::wstring GetSkinFile() override;
	virtual std::wstring GetWindowClassName() const override;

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


public:
	void CreateForm();

private:
	void ScreenToClientEx(POINT &pt);

	bool OnClicked(ui::EventArgs* arg);

	void OneSecondTimer();

	void HeartTimer();

	void ProcPostTimer();

	void AdvertTimer();

	void StartTimerTask();

	void StopTimerTask();

	void OnLoadEnd(int httpStatusCode);

	void OnBeforeContextMenu(CefRefPtr<CefContextMenuParams> params, CefRefPtr<CefMenuModel> model);

	void RewardInit();

	void JumpToLoginForm();

	void OnTopUp();

	void OnCheckOut(checkout::MsgBoxRet ret);

	void OnRewardItemClick(int nType, int isFocus, int x, int y, int w, int h, std::wstring& sDesc);

	void UpdateMemberInfo(float balance, int free_duration);

	void UpdateMemberReward(Json::Value rewardList);

	void PlayAdvert();


	std::string BuildHeartBeatParam();

private:
	std::wstring class_name_;
	std::wstring theme_directory_;
	std::wstring layout_xml_;

	//门店信息
	ui::Label*          lab_store_name;
	ui::Label*          lab_pc_number;
	//会员信息
	ui::Label*          lab_member_name;
	ui::Control*        ctl_member_header;
	ui::Control*        ctl_member_level;
	//余额信息
	ui::Label*          lab_account_balance;
	ui::Label*          lab_online_time;
	ui::Label*          lab_free_time;
	//上机信息
	ui::ButtonBox*      btn_lockpc;
	ui::ButtonBox*      btn_checkout;
	ui::ButtonBox*      btn_packnight;
	ui::ButtonBox*      btn_topup;
	//应用
	ui::Button*      btn_shop;
	ui::Button*      btn_wangyu_download;
	ui::Button*      btn_wangyu_index;
	ui::VBox *       vbox_cef;
	ui::RichEdit*    ad_title;
	ui::VBox *       ad_content;

	//cef control
	nim_comp::CefControlBase* cef_control_;


	//任务
	std::string        m_server_response;
	Json::Value        m_reward_list;

	LoginForm*          m_LoginForm;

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
	int               m_memberlevel;
	map<int, wstring> m_memberlevel_map;
	map<int, wstring> m_memberlevel_map2;

	// reward
	std::vector<RewardTask> m_reward_Tasks;

	//窗口拖动
	POINT point_off_;
	BOOL  m_wnd_moving;
	int   m_screen_width;
	int   m_screen_height;
	int   m_client_width;
	int   m_client_height;

	VirtualTileBox*	m_pRewardList;
	RewardProvider* m_DataProvider;

	//后台logout 标记
	bool  m_logout_flag; 

};
