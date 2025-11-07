#pragma once

namespace netfish {
	using namespace std;

#define API_HeartBeat                              "/web/extra/heartbeat"
#define API_Authentication                         "/web/extra/authentication" //登录
#define API_CheckOut                               "/web/extra/checkout" //下机
#define API_TaskResult                             "/web/extra/taskResult"
#define API_Init                                   "/web/extra/init"
#define API_ProcessInfo                            "/web/extra/processInfo"
#define API_RewardSave                            "/web/extra/rewardSave"
#define API_ResentMail                            "/web/extra/resentMail"
#define API_ResetPwd                            "/web/extra/resetPwd" //重设密码
#define API_ReFlush                            "/web/extra/reflush"

#define API_SgClientInit                            "/web/extra/sgClientInit" //开机初始化
#define API_ValidateBooking                         "/web/extra/validateBooking" //验证预定码
#define API_SendEmail                         "/web/extra/sendEmail" //发送验证码邮件
#define API_InitPwd                         "/web/extra/initPwd" //初始化密码

#define API_CheckOutLog                         "/web/extra/checkOutLog" //注销日志接口



	enum RewardType_e {
		Type_SJ = 1,
		Type_LJXF,
		Type_CZ,
	};

	class SdkCall {
	private:
		SdkCall() {};
	private:
		static SdkCall *m_instance;
	public:
		static SdkCall *getInstance()
		{
			if (m_instance == NULL)
			{
				m_instance = new SdkCall();
				//静态变量,程序退出的时候析构
				static CModeGC gc;
			}

			return m_instance;
		}
		class CModeGC {
		public:
			~CModeGC() {
				if (SdkCall::m_instance) {
					delete SdkCall::m_instance;
					SdkCall::m_instance = NULL;
				}
			}
		};

	public:
		string heartbeat(string &param, int *curlCode);
		string authentication(string &param, int *curlCode);
		string reflush(string &param, int *curlCode);

		string checkout(string &param, int *curlCode);
		string login_init(string &param, int *curlCode);
		string uploadprocinfo(string &param, int *curlCode);
		string rewardsave(string &param, int *curlCode);
		string resetpwd(string& param, int* curlCode);
		string resentmail(string& param, int* curlCode);
		string sendEmail(string& param, int* curlCode);
		string initPwd(string& param, int* curlCode);
		string validateBooking(string& param, int* curlCode);
		string sgClientInit(string& param, int* curlCode);
		string checkOutLog(string& param, int* curlCode);

		int download(const string& url, FILE *fd);
	};
}