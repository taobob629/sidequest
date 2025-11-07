#include <windows.h>
#include <iostream>
#include <tlhelp32.h>
#include <Psapi.h>

#pragma comment(lib,"psapi.lib")

#define NT_SUCCESS(Status) ((NTSTATUS)(Status) >= 0)
#define SystemProcessesAndThreadsInformation    5       // 功能号
typedef DWORD(WINAPI* PQUERYSYSTEM)(UINT, PVOID, DWORD, PDWORD);

// 线程状态的枚举常量
typedef enum _THREAD_STATE
{
	StateInitialized,    // 初始化状态
	StateReady,          // 准备状态
	StateRunning,        // 运行状态
	StateStandby,
	StateTerminated,     // 关闭
	StateWait,           // 等待
	StateTransition,     // 切换
	StateUnknown
}THREAD_STATE;

// 线程处于等待的原因的枚举常量
typedef enum _KWAIT_REASON
{
	Executive,
	FreePage,
	PageIn,
	PoolAllocation,
	DelayExecution,
	Suspended,
	UserRequest,
	WrExecutive,
	WrFreePage,
	WrPageIn,
	WrPoolAllocation,
	WrDelayExecution,
	WrSuspended,
	WrUserRequest,
	WrEventPair,
	WrQueue,
	WrLpcReceive,
	WrLpcReply,
	WrVirtualMemory,
	WrPageOut,
	WrRendezvous,
	Spare2,
	Spare3,
	Spare4,
	Spare5,
	Spare6,
	WrKernel,
	MaximumWaitReason
}KWAIT_REASON;

typedef LONG   NTSTATUS;
typedef LONG   KPRIORITY;

typedef struct _CLIENT_ID
{
	DWORD        UniqueProcess;
	DWORD        UniqueThread;
} CLIENT_ID, *PCLIENT_ID;

typedef struct _VM_COUNTERS
{
	SIZE_T        PeakVirtualSize;
	SIZE_T        VirtualSize;
	ULONG         PageFaultCount;
	SIZE_T        PeakWorkingSetSize;
	SIZE_T        WorkingSetSize;
	SIZE_T        QuotaPeakPagedPoolUsage;
	SIZE_T        QuotaPagedPoolUsage;
	SIZE_T        QuotaPeakNonPagedPoolUsage;
	SIZE_T        QuotaNonPagedPoolUsage;
	SIZE_T        PagefileUsage;
	SIZE_T        PeakPagefileUsage;
} VM_COUNTERS;

// 线程信息结构体
typedef struct _SYSTEM_THREAD_INFORMATION
{
	LARGE_INTEGER   KernelTime;
	LARGE_INTEGER   UserTime;
	LARGE_INTEGER   CreateTime;
	ULONG           WaitTime;
	PVOID           StartAddress;
	CLIENT_ID       ClientId;
	KPRIORITY       Priority;
	KPRIORITY       BasePriority;
	ULONG           ContextSwitchCount;
	LONG            State;// 状态,是THREAD_STATE枚举类型中的一个值
	LONG            WaitReason;//等待原因, KWAIT_REASON中的一个值
} SYSTEM_THREAD_INFORMATION, *PSYSTEM_THREAD_INFORMATION;


typedef struct _UNICODE_STRING
{
	USHORT Length;
	USHORT MaximumLength;
	PWSTR  Buffer;
} UNICODE_STRING, *PUNICODE_STRING;

// 进程信息结构体
typedef struct _SYSTEM_PROCESS_INFORMATION
{
	ULONG            NextEntryDelta;    // 指向下一个结构体的指针
	ULONG            ThreadCount;       // 本进程的总线程数
	ULONG            Reserved1[6];      // 保留
	LARGE_INTEGER    CreateTime;        // 进程的创建时间
	LARGE_INTEGER    UserTime;          // 在用户层的使用时间
	LARGE_INTEGER    KernelTime;        // 在内核层的使用时间
	UNICODE_STRING   ProcessName;       // 进程名
	KPRIORITY        BasePriority;
	ULONG            ProcessId;         // 进程ID
	ULONG            InheritedFromProcessId;
	ULONG            HandleCount;       // 进程的句柄总数
	ULONG            Reserved2[2];      // 保留
	VM_COUNTERS      VmCounters;
	IO_COUNTERS      IoCounters;
	SYSTEM_THREAD_INFORMATION Threads[5];    // 子线程信息数组
}SYSTEM_PROCESS_INFORMATION, *PSYSTEM_PROCESS_INFORMATION;

// 获取线程是被是否被挂起 1=表示线程被挂起  0=表示线程正常 -1=未知状态
int IsThreadSuspend(DWORD dwProcessID, DWORD dwThreadID)
{
	int nRet = 0;
	NTSTATUS Status = 0;

	PQUERYSYSTEM NtQuerySystemInformation = NULL;
	PSYSTEM_PROCESS_INFORMATION pInfo = { 0 };

	// 获取函数地址
	NtQuerySystemInformation = (PQUERYSYSTEM)GetProcAddress(LoadLibrary(L"ntdll.dll"), "NtQuerySystemInformation");

	DWORD   dwSize = 0;

	// 获取信息所需的缓冲区大小
	Status = NtQuerySystemInformation(SystemProcessesAndThreadsInformation,// 要获取的信息的类型
		NULL, // 用于接收信息的缓冲区
		0,  // 缓冲区大小
		&dwSize
	);

	// 申请缓冲区
	char* pBuff = new char[dwSize];
	pInfo = (PSYSTEM_PROCESS_INFORMATION)pBuff;
	if (pInfo == NULL)
		return -1;

	// 再次调用函数, 获取信息
	Status = NtQuerySystemInformation(SystemProcessesAndThreadsInformation, // 要获取的信息的类型
		pInfo, // 用于接收信息的缓冲区
		dwSize,  // 缓冲区大小
		&dwSize
	);
	if (!NT_SUCCESS(Status))
	{
		/*如果函数执行失败*/
		delete[] pInfo;
		return -1;
	}

	// 遍历结构体,找到对应的进程
	while (1)
	{
		// 判断是否还有下一个进程
		if (pInfo->NextEntryDelta == 0)
			break;

		// 判断是否找到了ID
		if (pInfo->ProcessId == dwProcessID)
		{

			// 找到该进程下的对应的线程,也就是遍历所有线程
			for (DWORD i = 0; i < pInfo->ThreadCount; i++)
			{
				if (pInfo->Threads[i].ClientId.UniqueThread == dwThreadID)
				{
					// 找到线程 
					// 如果线程被挂起
					if (pInfo->Threads[i].State == StateWait&& pInfo->Threads[i].WaitReason == Suspended)
					{
						nRet = 1;
						break;
					}
				}
			}
			break;
		}
		// 迭代到下一个节点
		pInfo = (PSYSTEM_PROCESS_INFORMATION)(((PUCHAR)pInfo) + pInfo->NextEntryDelta);
	}

	delete[] pBuff;
	return nRet;
}

// 设置进程状态 挂起/非挂起
int SuspendProcess(DWORD dwProcessID, BOOL fSuspend)
{
	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, dwProcessID);

	if (hSnapshot != INVALID_HANDLE_VALUE)
	{
		THREADENTRY32 te = { sizeof(te) };
		BOOL fOk = Thread32First(hSnapshot, &te);
		for (; fOk; fOk = Thread32Next(hSnapshot, &te))
		{
			if (te.th32OwnerProcessID == dwProcessID)
			{
				HANDLE hThread = OpenThread(THREAD_SUSPEND_RESUME, FALSE, te.th32ThreadID);
				if (hThread != NULL)
				{
					if (fSuspend)
					{
						if (IsThreadSuspend(dwProcessID, te.th32ThreadID) == 0)
						{
							SuspendThread(hThread);
						}
						else
						{
							return 0;
						}
					}
					else
					{
						if (IsThreadSuspend(dwProcessID, te.th32ThreadID) == 1)
						{
							ResumeThread(hThread);
						}
						else
						{
							return 0;
						}
					}
				}
				CloseHandle(hThread);
			}
		}

	}
	CloseHandle(hSnapshot);
	return 1;
}

//获取进程的状态
//返回-1，表示发生异常
//返回0，表示进程没有被挂起
//返回1，表示进程处于挂起状态
int GetProcessState(DWORD dwProcessID) {
	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, dwProcessID);

	if (hSnapshot != INVALID_HANDLE_VALUE) {
		DWORD state = 1;//先置1，一旦有线程还在运行就置0
		THREADENTRY32 te = { sizeof(te) };
		BOOL fOk = Thread32First(hSnapshot, &te);
		for (; fOk; fOk = Thread32Next(hSnapshot, &te)) {
			if (te.th32OwnerProcessID == dwProcessID) {
				HANDLE hThread = OpenThread(THREAD_SUSPEND_RESUME, FALSE, te.th32ThreadID);
				DWORD suspendCount = SuspendThread(hThread);//返回之前的挂起数，大于0表示已挂起
				ResumeThread(hThread);//马上恢复，这样不会对目标程序造成影响
				CloseHandle(hThread);
				if (suspendCount == 0) state = 0; //是个判断所有线程都挂起的好方法
			}
		}
		CloseHandle(hSnapshot);
		return state;
	}
	return -1;
}