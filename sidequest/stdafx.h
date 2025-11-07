// stdafx.h : 标准系统包含文件的包含文件，
// 或是经常使用但不常更改的
// 特定于项目的包含文件
//

#pragma once

#include "targetver.h"

#define WIN32_LEAN_AND_MEAN             // 从 Windows 头中排除极少使用的资料
 

#define APP_TITLE_NAME  L"Elixiresports"

// Windows 头文件: 
#include <windows.h>

// C 运行时头文件
#include <stdlib.h>
#include <string>
#include <vector>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>
#include <tlhelp32.h>
#include <mutex>
#include <io.h> 
#include <iostream>
#include <MMSystem.h>
#include <shlobj.h>
#include "shellapi.h " 

// TODO:  在此处引用程序需要的其他头文件

// base header
#include "base/base.h"

// duilib
#include "duilib/UIlib.h"

//ui components
#include "ui_components/ui_components.h"
#include "ui_components/ui_cef_control.h"

// qrcode
#include "qrcode/qrencode.h"
// widget
#include "msgbox.h"

//thread
#include "threads.h"
#include "heartthread.h"
#include "loginthread.h"
#include "procthread.h"
#include "AdvertThread.h"
//other
#include "closure.h"
#include "common.h"
#include "log.h"
//#include "config.h"
#include "curlimp.h"
#include "tinyxml2.h"

extern "C"
{
#include "curl\curl.h"
}

#include "json/json.h"
#include "SdkCall.h"
#include "SysCfg.h"
//bean
#include "BeanAuthentication.h"
//widget
#include "VirtualTileBox.h"
#include "RewardProvider.h"
#include "RewardItem.h"

//ui form
#include "PopToast.h"

#include "loginform.h"
#include "lockscreen.h"
#include "LockPwdBox.h"
#include "CheckOutMsgBox.h"

#include "new_password_form.h"
#include "forget_password_form.h"
#include "booking_tips_form.h"


#include "SideQuestDownload.h"
#include "TopUpBox.h"
#include "RewardToast.h"
#include "HomePage.h"
#include "Passwd.h"
#include "MainForm.h"
#include "LogOut.h"
#include "LockForm.h"
#include "WebSocket.h"
#include "main.h"
#define TEST_MODE   
//#define LOGOUT  