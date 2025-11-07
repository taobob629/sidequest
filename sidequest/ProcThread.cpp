#include "stdafx.h"
#include "ProcThread.h"

ProcThread::ProcThread(ThreadId thread_id, const char* name)
	: FrameworkThread(name), thread_id_(thread_id)
{

}

ProcThread::~ProcThread(void)
{

}

void ProcThread::Init()
{
	nbase::ThreadManager::RegisterThread(thread_id_);
}

void ProcThread::Cleanup()
{
	nbase::ThreadManager::UnregisterThread();

	QLOG_APP(L"DBThread Cleanup");
}