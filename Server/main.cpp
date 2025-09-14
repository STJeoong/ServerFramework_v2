#include <fstream>
#include <TJF.h>
#include "Handler.h"
#include <DbgHelp.h>
#include <csignal>

#pragma comment(lib, "DbgHelp.lib")
using json = nlohmann::json;

static LONG WINAPI createDump(EXCEPTION_POINTERS* exceptPointers)
{
	HANDLE hFile = CreateFile(L"C:/Users/taejeong/source/repos/ServerFramework_v2/Server/x64/dumpfile.dmp", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	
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

	try
	{
		std::ifstream fstream("config.json");
		json j = json::parse(fstream);
		WorldConfig config = {};
		j.get_to(config);

		TJF::setNetwork(config.netConfig, new Handler(config));
		TJF::run(config.netThreadCnt, config.threadPoolCnt);
	}
	catch (const std::exception& e)
	{
		std::cout << e.what();
	}

	return 0;
}