#pragma once
#include "threads.h"
class LoginThread : public nbase::FrameworkThread
{
public:
	LoginThread(enum ThreadId thread_id, const char* name);
	~LoginThread();

private:
	virtual void Init() override;
	virtual void Cleanup() override;
private:
	enum ThreadId thread_id_;
};
