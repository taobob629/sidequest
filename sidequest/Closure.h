#pragma once
//#include "util.h"
#include "base/callback/callback.h"

//投递任务到UI线程
void Post2UI(const StdClosure &closure);

//投递任务到全局Misc线程
void Post2GlobalMisc(const StdClosure &closure);

//投递任务到心跳线程
void Post2HeartBeat(const StdClosure &closure);

void Post2Login(const StdClosure &closure);

void Post2Advert(const StdClosure &closure);

