#pragma once
#include "resource.h"

typedef enum MSGTYPE_UI
{
	// 内部保留消息
	UIMSG_TRAYICON = WM_USER + 1,
	// 程序自定义消息
	UIMSG_USER = WM_USER + 100,

	WM_TRAYICON_CLOSE,
	WM_TRAYICON_NOTIFY,

}MSGTYPE_UI;

class MainThread : public nbase::FrameworkThread
{
public:
	MainThread() : nbase::FrameworkThread("MainThread") {}
	virtual ~MainThread() {}

private:
	/**
	* 虚函数，初始化主线程
	* @return void	无返回值
	*/
	virtual void Init() override;

	/**
	* 虚函数，主线程退出时，做一些清理工作
	* @return void	无返回值
	*/
	virtual void Cleanup() override;

	/**
	* 主线程开始循环前，登录倒计时线程先开始循环
	* @return void	无返回值
	*/
	void PreMessageLoop();

	/**
	* 主线程结束循环前，其他线程先结束循环
	* @return void	无返回值
	*/
	void PostMessageLoop();

private:
	std::unique_ptr<LoginThread>	login_thread_;
	std::unique_ptr<HeartThread>	heart_thread_;
	std::unique_ptr<ProcThread>	    proc_thread_;
	std::unique_ptr<AdvertThread>	    advert_thread_;


};


extern HINSTANCE ghInstance;
