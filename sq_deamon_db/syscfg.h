#pragma once
#include <string>
namespace netfish {
	using namespace std;
	class SysCfg {
	private:
		SysCfg() {};
	private:
		static SysCfg *m_instance;
	public:
		static SysCfg *getInstance()
		{
			if (m_instance == NULL)
			{
				m_instance = new SysCfg();
				//静态变量,程序退出的时候析构
				static CSysCfgGC gc;
			}

			return m_instance;
		}
		class CSysCfgGC {
		public:
			~CSysCfgGC() {
				if (SysCfg::m_instance) {
					delete SysCfg::m_instance;
					SysCfg::m_instance = NULL;
				}
			}
		};
	private:

	public:
		int load_config(string config_path);
		string get_host();
		string get_store_name();
		string get_net_prefix();
		string get_lock_pwd();
		string get_uid();
		string get_device_ip();
		string get_sidequest_index();
		string get_reward_default_tips();
		string get_shopping_url();
		string get_websocket_url();
		string get_book_name();
		void   set_device_ip(string &ip);
		void   set_lock_pwd(string &pwd);
		void   set_uid(string &uid);
		void   set_book_name(string bookName);
		int    get_store_id();
		int    get_timeout();
		int    get_procreport_interval();
		int    get_count_down();

		string GetRequestUrl(const char *api);

	private:
		string m_host;           //服务器ip:port
		int    m_store_id;       //门店id
		string m_store_name;     //门店名称
		int    m_timeout;        //网络请求超时时长
		int    m_count_down;     //登录超时
		string m_net_prefix;     //本地网卡ip前缀
								 //全局参数
		string m_lock_pwd;       //锁屏密码
		string m_uid;	         //用户id
		string m_device_ip;      //设备ip

		string m_shopping_url;   //商城url

		string m_book_name;

		string m_sidequest_index;
		string m_reward_default_tips;

		string m_ProcReport_Interval;

		string m_WebSocket_url;

	};
}