#include "stdafx.h"
#include "AdvertThread.h"

AdvertThread::AdvertThread(ThreadId thread_id, const char* name)
	: FrameworkThread(name), thread_id_(thread_id)
{

}

AdvertThread::~AdvertThread(void)
{

}

void AdvertThread::Init()
{
	nbase::ThreadManager::RegisterThread(thread_id_);
}

void AdvertThread::Cleanup()
{
	nbase::ThreadManager::UnregisterThread();

	QLOG_APP(L"Thread Cleanup");
}