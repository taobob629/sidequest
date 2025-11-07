#include "stdafx.h"
#include "base/thread/thread_manager.h"

void Post2UI(const StdClosure &closure)
{
	nbase::ThreadManager::PostTask(kThreadUI, closure);
}

void Post2GlobalMisc(const StdClosure &closure)
{
	nbase::ThreadManager::PostTask(kThreadGlobalMisc, closure);
}

void Post2HeartBeat(const StdClosure &closure)
{
	nbase::ThreadManager::PostTask(kThreadHeart, closure);
}

void Post2Advert(const StdClosure &closure)
{
	nbase::ThreadManager::PostTask(kThreadAdvert, closure);
}

void Post2Login(const StdClosure &closure)
{
	nbase::ThreadManager::PostTask(KThreadLogin, closure);
}