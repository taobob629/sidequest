#include "stdafx.h"
#include "LoginThread.h"

LoginThread::LoginThread(ThreadId thread_id, const char* name)
	: FrameworkThread(name), thread_id_(thread_id)
{

}

LoginThread::~LoginThread(void)
{

}

void LoginThread::Init()
{
	nbase::ThreadManager::RegisterThread(thread_id_);
}

void LoginThread::Cleanup()
{
	nbase::ThreadManager::UnregisterThread();

	QLOG_APP(L"DBThread Cleanup");
}