#include "stdafx.h"

namespace netfish {
	string SdkCall::heartbeat(string &param, int *curlCode)
	{
		string str;

		char *out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_HeartBeat).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);
	
		if (out) {
			str = out;
			free(out);
		}

		return str;
	}
	string SdkCall::authentication(string &param, int *curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_Authentication).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);
	
		if (out) {
			str = out;
			free(out);
		}

		return str;
	}

	string SdkCall::reflush(string &param, int *curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_ReFlush).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);

		if (out) {
			str = out;
			free(out);
		}

		return str;
	}


	string SdkCall::checkout(string &param, int *curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_CheckOut).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);
	
		if (out) {
			str = out;
			free(out);
		}

		return str;
	}
	string SdkCall::login_init(string &param, int *curlCode)
	{
		string str;
		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_Init).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);
		
		if (out) {
			str = out;
			free(out);
		}

		return str;
	}
	string SdkCall::uploadprocinfo(string &param, int *curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_ProcessInfo).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);
	
		if (out) {
			str = out;
			free(out);
		}

		return str;
	}
	string SdkCall::rewardsave(string &param, int *curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_RewardSave).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);
	
		if (out) {
			str = out;
			free(out);
		}

		return str;
	}
	string SdkCall::resetpwd(string& param, int* curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_ResetPwd).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);

		if (out) {
			str = out;
			free(out);
		}

		return str;
	}
	string SdkCall::resentmail(string& param, int* curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_ResentMail).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);

		if (out) {
			str = out;
			free(out);
		}

		return str;
	}

	string SdkCall::sendEmail(string& param, int* curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_SendEmail).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);

		if (out) {
			str = out;
			free(out);
		}

		return str;
	}
	string SdkCall::initPwd(string& param, int* curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_InitPwd).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);

		if (out) {
			str = out;
			free(out);
		}

		return str;
	}
	string SdkCall::validateBooking(string& param, int* curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_ValidateBooking).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);

		if (out) {
			str = out;
			free(out);
		}

		return str;
	}
	string SdkCall::sgClientInit(string& param, int* curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_SgClientInit).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);

		if (out) {
			str = out;
			free(out);
		}

		return str;
	}

	string SdkCall::checkOutLog(string& param, int* curlCode)
	{
		string str;

		char* out = curl_http_post(SysCfg::getInstance()->GetRequestUrl(API_CheckOutLog).c_str(), param.c_str(), param.size(), SysCfg::getInstance()->get_timeout(), curlCode);

		if (out) {
			str = out;
			free(out);
		}

		return str;
	}



	int SdkCall::download(const string& url, FILE *fd)
	{
		return curl_download(url.c_str(), SysCfg::getInstance()->get_timeout(), fd);
	}


	//利用线程实现异步

}


