#pragma once
#include "WebSocket.h"
using namespace std;
///< 枚举窗口参数
typedef struct
{
	HWND    hwndWindow;     // 窗口句柄
	DWORD   dwProcessID;    // 进程ID
}EnumWindowsArg;

class LoginForm : public ui::WindowImplBase
{
public:
	LoginForm(const std::wstring& class_name, const std::wstring& theme_directory, const std::wstring& layout_xml);
	~LoginForm();

	/**
	* 一下三个接口是必须要覆写的接口，父类会调用这三个接口来构建窗口
	* GetSkinFolder		接口设置你要绘制的窗口皮肤资源路径
	* GetSkinFile			接口设置你要绘制的窗口的 xml 描述文件
	* GetWindowClassName	接口设置窗口唯一的类名称
	*/
	virtual std::wstring GetSkinFolder() override;
	virtual std::wstring GetSkinFile() override;
	virtual std::wstring GetWindowClassName() const override;
	virtual LRESULT OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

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
	static BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam);
	static void ShowCustomWindow(const std::wstring& class_name, const std::wstring& theme_directory, const std::wstring& layout_xml);
private:
	bool OnClicked(ui::EventArgs* arg);

	bool ProduceQrcode(const std::string& source_str, const std::string& out_bmp, int* width);

	void LoginCountDown();

	void StartTask();

	void ConnectServer();

	void PrepareJumpToHome();

	void ShowQrCode();

	void sgClientInit();


	void getDeviceIp();

	void OnWebsocketResponse(const std::string& message);

	//BOOL ShutDown();

	DWORD getProcessId(LPCTSTR lpProcessName);
	HWND GetWindowHwndByPID(DWORD dwProcessID);
private:
	std::wstring class_name_;
	std::wstring theme_directory_;
	std::wstring layout_xml_;

	std::string  m_qrcode_path;
	ui::Button* btn_login;
	ui::Button* btn_qrcode_;
	ui::Button* btn_forget_;

	ui::Label* lb_qrcode;

	ui::HBox* hbox_qrcode;
	ui::Label* lb_count_down;
	ui::RichEdit* et_user_id;
	ui::RichEdit* et_user_pwd;
	ui::RichEdit* et_book_name_;


	nbase::WeakCallbackFlag count_timer_;
	nbase::WeakCallbackFlag login_query_timer_;
	easywsclient::WebSocket::pointer web_socket_;

	int       m_count_down;

	int       m_timems_delay;

	bool  m_login_over;

	bool  m_esc_quit;

	bool  m_ws_connect_complete;

	bool  m_jump_home;

};
