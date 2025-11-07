#include "stdafx.h"

using namespace tinyxml2;

namespace netfish {
	int SysCfg::load_config(string config_path)
	{
		int XmlErr, Ret;
		tinyxml2::XMLDocument XmlDoc;
		XMLElement *RootNode = NULL;
		XMLElement *SubNode = NULL;
		XMLElement *SubNode2 = NULL;
		const char *pNodeName;
		const char *pAttributeValue;

		m_count_down = 300;

		m_device_ip = "";

		Ret = -1;

		XmlErr = XmlDoc.LoadFile(config_path.c_str());
		if (XmlErr != XML_SUCCESS)
		{
			QLOG_ERR(L" Failed to Parser XML:{0} \n") << XmlErr;
			goto Exit;
		}

		RootNode = XmlDoc.RootElement();
		if (RootNode == NULL)
		{
			QLOG_ERR(L"Failed to Get Root Node \n");
			goto Exit;
		}

		pNodeName = RootNode->Value();
		if (pNodeName == NULL)
		{
			QLOG_ERR(L"Failed to Root Node Text \n");
			goto Exit;
		}

		if (strcmp(pNodeName, "NetFish") != 0)
		{
			QLOG_ERR(L"Recieved XML Root Node Name not match. \n");
			goto Exit;
		}

		SubNode = RootNode->FirstChildElement();
		while (SubNode)
		{
			pNodeName = SubNode->Value();
			if (pNodeName != NULL)
			{
				if (strcmp(pNodeName, "Server") == 0)
				{
					m_host = SubNode->Attribute("host")? SubNode->Attribute("host"):"";
					m_timeout = SubNode->Attribute("timeout") ? strtol(SubNode->Attribute("timeout"), NULL, 0) : 10;
				}
				else if (strcmp(pNodeName, "Store") == 0)
				{
					m_store_id = SubNode->Attribute("id") ? strtol(SubNode->Attribute("id"), NULL, 0):0;
					m_store_name = SubNode->Attribute("name")? SubNode->Attribute("name"):"";
				}
				else if (strcmp(pNodeName, "IpPrefix") == 0)
				{
					m_net_prefix = SubNode->Attribute("val") ? SubNode->Attribute("val") : "";
				}
				else if (strcmp(pNodeName, "Reward") == 0)
				{
					m_reward_default_tips = SubNode->Attribute("default_tips") ? SubNode->Attribute("default_tips") : "";
				}
				else if (strcmp(pNodeName, "WyIndex") == 0)
				{
					m_sidequest_index = SubNode->Attribute("val") ? SubNode->Attribute("val") : "";
				}
				else if (strcmp(pNodeName, "ShopUrl") == 0)
				{
					m_shopping_url = SubNode->Attribute("val") ? SubNode->Attribute("val") : "";
				}
				else if (strcmp(pNodeName, "LogOutUrl") == 0)
				{
					m_logout_url = SubNode->Attribute("val") ? SubNode->Attribute("val") : "";
				}
				else if (strcmp(pNodeName, "WebsocketUrl") == 0)
				{
					m_WebSocket_url = SubNode->Attribute("val") ? SubNode->Attribute("val") : "";
				}
				else if (strcmp(pNodeName, "DeviceIp") == 0)
				{
					m_device_ip = SubNode->Attribute("val") ? SubNode->Attribute("val") : "";
				}
				else if (strcmp(pNodeName, "TmpDir") == 0)
				{
					m_tmp_dir = SubNode->Attribute("val") ? SubNode->Attribute("val") : "";
				}
				else if (strcmp(pNodeName, "ProcReportInterval") == 0)
				{
					m_ProcReport_Interval = SubNode->Attribute("val") ? SubNode->Attribute("val") : "30";					
				}
				else if (strcmp(pNodeName, "CountDown") == 0)
				{

					m_count_down = SubNode->Attribute("val") ? strtol(SubNode->Attribute("val"), NULL, 0) : 300;
					if (m_count_down <= 10) {
						m_count_down = 300;
					}
				}
				else if (strcmp(pNodeName, "Sound") == 0)
				{
					int index = SubNode->Attribute("index") ? atoi(SubNode->Attribute("index")) : 100;
					SubNode2 = SubNode->FirstChildElement();
					while (SubNode2) 
					{
						int sIndex = SubNode2->Attribute("index") ? atoi(SubNode2->Attribute("index")) : 200;
						if (index == sIndex) {
							int key = SubNode2->Attribute("duration") ? atoi(SubNode2->Attribute("duration")):0;
							string value = SubNode2->Attribute("wav") ? SubNode2->Attribute("wav") : "";
							m_sound_map.insert(map<int, string>::value_type(key, value));
						}
						SubNode2 = SubNode2->NextSiblingElement();
					}
				}
				else if (strcmp(pNodeName, "QrCode") == 0)
				{
					m_qrcode_enable = SubNode->Attribute("enable") ? atoi(SubNode->Attribute("enable")) : 1;
				}
				else if (strcmp(pNodeName, "WsOption") == 0)
				{
					m_ws_enable = SubNode->Attribute("enable") ? atoi(SubNode->Attribute("enable")) : 1;
				}
				else if (strcmp(pNodeName, "ReqHeader") == 0)
				{
					SubNode2 = SubNode->FirstChildElement();
					while (SubNode2)
					{
						string key = SubNode2->Attribute("field") ? SubNode2->Attribute("field") : "null";
						string value = SubNode2->Attribute("val") ? SubNode2->Attribute("val") : "null";
						m_req_header.insert(map<string, string>::value_type(key, value));

						SubNode2 = SubNode2->NextSiblingElement();
					}
				}
			}
			SubNode = SubNode->NextSiblingElement();
		}

		Ret = 0;
	Exit:
		return Ret;
	}
	string SysCfg::get_websocket_url()
	{
		return m_WebSocket_url;
	}

	string SysCfg::get_host()
	{
		return m_host;
	}
	string SysCfg::get_store_name()
	{
		return m_store_name;
	}
	string SysCfg::get_shopping_url() 
	{
		return m_shopping_url;
	}
	string SysCfg::get_logout_url()
	{
		return m_logout_url;
	}
	string SysCfg::get_net_prefix()
	{
		return m_net_prefix;
	}
	string SysCfg::get_lock_pwd()
	{
		return m_lock_pwd;
	}
	string SysCfg::get_uid()
	{
		return m_uid;
	}
	string SysCfg::get_device_ip()
	{
		return m_device_ip;
	}
	int    SysCfg::get_store_id()
	{
		return m_store_id;
	}
	int    SysCfg::get_timeout()
	{
		return m_timeout;
	}

	void   SysCfg::set_device_ip(string &ip)
	{
		m_device_ip = ip;
	}
	void   SysCfg::set_lock_pwd(string &pwd)
	{
		m_lock_pwd = pwd;
	}
	void   SysCfg::set_uid(string &uid)
	{
		m_uid = uid;
	}
	map<int, string> SysCfg::get_sound_map()
	{
		return m_sound_map;
	}

	string SysCfg::GetRequestUrl(const char *api)
	{
		string httpPrefix = "http://";
		string url = httpPrefix + m_host + api;

		return url;
	}

	string SysCfg::get_sidequest_index()
	{
		return m_sidequest_index;
	}
	string SysCfg::get_reward_default_tips()
	{
		return m_reward_default_tips;
	}

	int  SysCfg::get_procreport_interval()
	{
		return atoi(m_ProcReport_Interval.c_str());
	}
	string SysCfg::get_book_name()
	{
		return m_book_name;
	}

	void SysCfg::set_book_name(string bookName) 
	{
		m_book_name = bookName;
	}

	int    SysCfg::get_count_down()
	{
		return m_count_down;
	}

	int    SysCfg::is_get_device_ip()
	{
		return m_got_device_ip;
	}
	void   SysCfg::has_deviceip_flag()
	{
		m_got_device_ip = 1;
	}

	map<string, string> SysCfg::get_req_header()
	{
		return m_req_header;
	}
	int SysCfg::get_qrcode_enable() {
		return m_qrcode_enable;
	}

	int SysCfg::get_ws_enable() {
		return m_ws_enable;
	}

	void SysCfg::set_new_passwd_box_flag(int flag)
	{
		m_new_passwd_box_show = flag;
	}
	int SysCfg::get_new_passwd_box_flag()
	{
		return m_new_passwd_box_show;
	}

	string SysCfg::get_tmp_dir()
	{
		return m_tmp_dir;
	}

}