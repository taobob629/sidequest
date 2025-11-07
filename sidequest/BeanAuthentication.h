#pragma once

namespace netfish {
	using namespace std;

	//进程信息
	typedef struct _ProcInfo_s {
		int    id;
		string proc_name;
		string game_name;
	}ProcInfo;

	//任务信息
	typedef struct _TaskInfo_s {
		int      id;
		int      type;
		int      threshold;
		int      level;
		string      couponid;
		string   name;
		string   description;
		string   url;
		string   url2;
	}TaskInfo;

	//广告
	typedef struct _AdvertInfo_s {
		int    id;
		int    store_id;
		int    position;
		int    sort;
		long   expire;
		string    enabled;
		string content;
		string create_time;
		string name;
		string link;
		string url;
	}AdInfo;

	class BeanAuth {
	private:
		BeanAuth();
	private:
		static BeanAuth *m_instance;
	public:
		static BeanAuth *getInstance()
		{
			if (m_instance == NULL)
			{
				m_instance = new BeanAuth();
				//静态变量,程序退出的时候析构
				static CAuthBeanGC gc;
			}

			return m_instance;
		}
		class CAuthBeanGC {
		public:
			~CAuthBeanGC() {
				if (BeanAuth::m_instance) {
					delete BeanAuth::m_instance;
					BeanAuth::m_instance = NULL;
				}
			}
		};
	private:
		int m_code;
		string m_msg;
		string m_member_id;      //会员ID
		string m_member_code;    //会员卡号
		string m_member_name;    //会员名称	
		string m_member_photo;   //会员头像
		string m_store_id;       //门店ID
		string m_last_login_time;//本次登录时间(秒）
		string m_pc_no;          //设备名称
		int    m_login_status;   //登录状态，1：已登录，0：未登录
		int    m_member_level;   //会员等级	
		int    m_free_duration;  //免费时长

		float  m_balance;        //会员余额(分)
	public:
		int build(const string &info);
		int get_retcode();
		int get_member_login_status();
		int get_member_level();
		int get_member_free_duration();
		float get_member_balance();
		void  set_member_balance(float balance);
		string get_retmsg();
		string get_verify_code();
		string get_member_id();
		string get_member_code();
		string get_member_name();
		string get_member_photo();
		string get_store_id();
		string get_member_login_time();
		string get_member_pc_no();
		string get_desc_by_reward_type_level(int type,int level);
		string get_auth_code();

		string get_login_field();

		int    get_admin();

		void set_member_consume(float consume);
		float get_member_consume();

		vector<ProcInfo*> get_proc_vec();
		vector<TaskInfo*> get_task_vec();
		vector<AdInfo*> get_advert_vec();

	private:
		string m_member_info;

		Json::Reader reader;
		Json::Value  root;
		Json::Value  data_obj;
		Json::Value procArray;
		Json::Value taskArray;
		Json::Value advertArray;

		bool  m_build_flag;

		vector<ProcInfo*>  vec_proc;     //进程字典
		vector<TaskInfo*>  vec_task;     //任务字典
		vector<AdInfo*>  vec_advert;     //任务字典

		float            m_consume;

	};
}