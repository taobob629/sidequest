#pragma once
#include "threads.h"

class HeartThread : public nbase::FrameworkThread
{
public:
	HeartThread(enum ThreadId thread_id, const char* name);
	~HeartThread();

private:
	virtual void Init() override;
	virtual void Cleanup() override;
private:
	enum ThreadId thread_id_;
};