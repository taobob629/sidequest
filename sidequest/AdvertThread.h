#pragma once
#include "threads.h"

class AdvertThread : public nbase::FrameworkThread
{
public:
	AdvertThread(enum ThreadId thread_id, const char* name);
	~AdvertThread();

private:
	virtual void Init() override;
	virtual void Cleanup() override;
private:
	enum ThreadId thread_id_;
};