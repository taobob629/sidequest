#pragma once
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
		string get_logout_url();
		string get_tmp_dir();
		void set_booking_code(const std::string& code) { booking_code_ = code; }
		std::string get_booking_code() const { return booking_code_; }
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
		int    is_get_device_ip();
		void   has_deviceip_flag();

		map<int, string> get_sound_map();
		string GetRequestUrl(const char *api);

		map<string, string> get_req_header();
		int get_qrcode_enable();
		int get_ws_enable();
		void set_new_passwd_box_flag(int flag);
		int get_new_passwd_box_flag();



	private:
		string m_host;           //服务器ip:port
		std::string booking_code_;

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
		string m_logout_url;   //下机url

		int   m_got_device_ip;   //是否获取到deviceip

		string m_book_name;

		string m_sidequest_index;
		string m_reward_default_tips;

		string m_ProcReport_Interval;

		string m_WebSocket_url;

		map<int, string> m_sound_map;

		int    m_qrcode_enable;   //是否启用扫码登录
		int    m_ws_enable;   //是否启用websocket

		map<string, string> m_req_header;

		int  m_new_passwd_box_show;
		string   m_tmp_dir;
	};
}