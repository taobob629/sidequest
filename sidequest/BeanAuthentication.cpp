#include "stdafx.h"

namespace netfish {
	BeanAuth::BeanAuth() {
		m_build_flag = false;
		m_consume = 0.0;
	}
	int BeanAuth::build(const string &info)
	{
		QLOG_APP(L"login:{0}") << info;
		int ret = 1;

		m_build_flag = false;

		if (reader.parse(info, root)) {
			m_member_info = info;
			ret = 0;
			m_build_flag = true;

			data_obj = root["data"];

			//进程字典解析
			procArray = data_obj["procDict"];
			for (int i = 0; i < procArray.size(); i++)
			{
				ProcInfo *p = new ProcInfo;
				p->id = procArray[i]["id"].asInt();
				p->game_name = procArray[i]["gameName"].asString();
				p->proc_name = procArray[i]["processName"].asString();
				vec_proc.push_back(p);
			}
			//任务字典解析
			taskArray = data_obj["taskDict"];
			for (int i = 0; i < taskArray.size(); i++)
			{
				TaskInfo *p = new TaskInfo;
				p->id = taskArray[i]["id"].asInt();
				p->type = taskArray[i]["type"].asInt();
				p->threshold = taskArray[i]["threshold"].asInt();
				p->level = taskArray[i]["level"].asInt();

				p->name = taskArray[i]["name"].asString();
				p->description = taskArray[i]["description"].asString();
				p->url = taskArray[i]["url"].isNull() ? "" : taskArray[i]["url"].asString();
				p->url2 = taskArray[i]["url2"].isNull() ? "" : taskArray[i]["url2"].asString();
				p->couponid = taskArray[i]["couponId"].isNull() ? "" : taskArray[i]["couponId"].asString();
				vec_task.push_back(p);
			}
			//广告
			advertArray = data_obj["advertId"];
			for (int i = 0; i < advertArray.size(); i++)
			{
				AdInfo *p = new AdInfo;
				p->id = advertArray[i]["id"].asInt();
				p->store_id = advertArray[i]["type"].asInt();
				p->position = advertArray[i]["threshold"].asInt();
				p->sort = advertArray[i]["level"].asInt();
				p->expire = advertArray[i]["expire"].asInt();
				p->name = advertArray[i]["name"].asString();
				p->link = advertArray[i]["link"].asString();
				p->url = advertArray[i]["url"].isNull() ? "" : advertArray[i]["url"].asString();
				p->content = advertArray[i]["content"].isNull() ? "" : advertArray[i]["url2"].asString();
				p->enabled = advertArray[i]["enabled"].isNull() ? "" : advertArray[i]["couponId"].asString();
				p->create_time = advertArray[i]["createTime"].isNull() ? "" : advertArray[i]["createTime"].asString();

				vec_advert.push_back(p);
			}
		}

		return ret;
	}

	int BeanAuth::get_retcode()
	{
		return root["code"].isNull() ? -100 : root["code"].asInt();
	}

	string BeanAuth::get_retmsg()
	{
		return root["msg"].isNull() ? "nothing" : root["msg"].asString();
	}

	string BeanAuth::get_auth_code()
	{
		return data_obj["authCode"].isNull() ? "0" : data_obj["authCode"].asString();;
	}


	string BeanAuth::get_verify_code()
	{
		return data_obj["verify_code"].isNull() ? "0" : data_obj["verify_code"].asString();
	}

	int BeanAuth::get_member_login_status()
	{
		string val = data_obj["loginStatus"].isNull() ? "0" : data_obj["loginStatus"].asString();
		return atoi(val.c_str());
	}
	int BeanAuth::get_member_level()
	{
		string val = data_obj["memberLevel"].isNull() ? "0" : data_obj["memberLevel"].asString();
		return atoi(val.c_str());
	}
	int BeanAuth::get_member_free_duration()
	{
		string val = data_obj["freeDuration"].isNull() ? "0" : data_obj["freeDuration"].asString();
		return atoi(val.c_str());
	}
	float BeanAuth::get_member_balance()
	{
		string val = data_obj["balance"].isNull() ? "0" : data_obj["balance"].asString();
		return atof(val.c_str());
	}

	void  BeanAuth::set_member_balance(float balance)
	{
		data_obj["balance"] = std::to_string(balance);
	}

	string BeanAuth::get_member_id()
	{
		return data_obj["memberId"].isNull() ? "0" : data_obj["memberId"].asString();
	}
	string BeanAuth::get_member_code()
	{
		return data_obj["memberCode"].isNull() ? "0" : data_obj["memberCode"].asString();
	}
	string BeanAuth::get_member_name()
	{
		return data_obj["memberName"].isNull() ? "" : data_obj["memberName"].asString();

	}
	string BeanAuth::get_member_photo()
	{
		return data_obj["memberPhoto"].isNull() ? "" : data_obj["memberPhoto"].asString();
	}
	string BeanAuth::get_store_id()
	{
		return data_obj["storeId"].isNull() ? "0" : data_obj["storeId"].asString();
	}
	string BeanAuth::get_member_login_time()
	{
		return data_obj["lastLoginTime"].isNull() ? "" : data_obj["lastLoginTime"].asString();
	}
	string BeanAuth::get_member_pc_no()
	{
		return data_obj["pcNo"].isNull() ? "0" : data_obj["pcNo"].asString();
	}

	int BeanAuth::get_admin()
	{
		return data_obj["admin"].isNull() ? 0 : data_obj["admin"].asInt();
	}

	vector<ProcInfo*> BeanAuth::get_proc_vec()
	{
		return vec_proc;
	}
	vector<TaskInfo*> BeanAuth::get_task_vec()
	{
		return vec_task;
	}

	vector<AdInfo*> BeanAuth::get_advert_vec()
	{
		return vec_advert;
	}

	string BeanAuth::get_desc_by_reward_type_level(int type, int level)
	{
		for (auto pos = vec_task.begin(); pos != vec_task.end(); ++pos) {
			if (((*pos)->type == type) && ((*pos)->level == level)) {
				return (*pos)->description;
			}
		}

		return "";
	}

	void BeanAuth::set_member_consume(float consume)
	{
		m_consume = consume;
	}
	float BeanAuth::get_member_consume()
	{
		return m_consume;
	}

	string BeanAuth::get_login_field()
	{
		Json::Value out;
		
		Json::Value fieldArray = data_obj["fields"];
		for (int i = 0; i < fieldArray.size(); i++) {
			string key = fieldArray[i].asString();
			out[key] = data_obj[key];
		}
		out["deviceIp"] = SysCfg::getInstance()->get_device_ip().c_str();
		out["appointmentMsg"] = SysCfg::getInstance()->get_book_name().c_str();

		std::string param = out.toStyledString();

		return  param;
	}


}