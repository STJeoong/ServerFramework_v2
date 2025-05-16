#include <TJF.h>
#include <iostream>
#include <csignal>
class Handler : public IEventHandler
{
public:
	virtual void handleConnect(int serial) override
	{
		std::cout << "connected\n";
	}
	virtual void handleConnectFail() override
	{
		std::cout << "connect fail\n";
	}
	virtual void handleDisconnect(int serial) override
	{
		std::cout << "disconnected\n";
	}
	virtual void handlePacket(int serial, char* data) override
	{
	}
	virtual void handleTimer(int timerEvt) override
	{
	}
	virtual void handleTerminate() override
	{
		TJF::disconnect(0);
		std::cout << "terminated\n";
	}
};
#include <queue>
#include <vector>
#include <iostream>
#include <format>
#include <DbgHelp.h>
#pragma comment(lib, "DbgHelp.lib")
static LONG WINAPI createDump(EXCEPTION_POINTERS* exceptPointers)
{
	HANDLE hFile = CreateFile(L"C:/Users/taejeong/source/repos/ServerFramework_v2/Client/x64/dumpfile.dmp", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	if (hFile != INVALID_HANDLE_VALUE)
	{
		MINIDUMP_EXCEPTION_INFORMATION mdei;
		mdei.ThreadId = GetCurrentThreadId();
		mdei.ExceptionPointers = exceptPointers;
		mdei.ClientPointers = FALSE;

		MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), hFile, MiniDumpNormal, &mdei, NULL, NULL);

		CloseHandle(hFile);
	}
	return EXCEPTION_EXECUTE_HANDLER;
}
int main()
{
	std::signal(SIGINT, [](int) { TJF::terminate(); });
	SetUnhandledExceptionFilter(createDump);

	NetworkConfig config = {};
	config.ip = "127.0.0.1";
	config.port = 9090;
	config.network = "client";
	TJF::setNetwork(config, new Handler());
	TJF::run(1, 1);
	return 0;
}