#include "stdafx.h"
#include "HeartThread.h"

HeartThread::HeartThread(ThreadId thread_id, const char* name)
	: FrameworkThread(name), thread_id_(thread_id)
{

}

HeartThread::~HeartThread(void)
{

}

void HeartThread::Init()
{
	nbase::ThreadManager::RegisterThread(thread_id_);
}

void HeartThread::Cleanup()
{
	nbase::ThreadManager::UnregisterThread();

	QLOG_APP(L"DBThread Cleanup");
}