#pragma once
#include "threads.h"

class ProcThread : public nbase::FrameworkThread
{
public:
	ProcThread(enum ThreadId thread_id, const char* name);
	~ProcThread();

private:
	virtual void Init() override;
	virtual void Cleanup() override;
private:
	enum ThreadId thread_id_;
};