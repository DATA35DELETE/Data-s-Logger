#include <stdio.h>

#ifdef WIN32

#include <windows.h>

#else

#include <unistd.h>

#endif

#include <dlogger.h>

int main()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    dlogger* logStruct;
    dlogger_init(logStruct, logOfConsole, "main.log");

    int q1 = dlogger_log_info(logStruct, "bu bir info mesajidir");

#ifdef WIN32

Sleep(1000);

#else

sleep(1);

#endif


    q1 = dlogger_log_debug(logStruct, "bu bir debug mesajidir");

#ifdef WIN32

Sleep(1000);

#else

sleep(1);

#endif


    q1 = dlogger_log_trace(logStruct, "bu bir trace mesajidir");

#ifdef WIN32

Sleep(1000);

#else

sleep(1);

#endif


    q1 = dlogger_log_warn(logStruct, "bu bir warning mesajidir");

#ifdef WIN32

Sleep(1000);

#else

sleep(1);

#endif


    q1 = dlogger_log_err(logStruct, "bu bir error mesajidir");

#ifdef WIN32

Sleep(1000);

#else

sleep(1);

#endif


    q1 = dlogger_log_ftl(logStruct, "bu bir ftl mesajidir");

#ifdef WIN32

Sleep(1000);

#else

sleep(1);

#endif


    return 0;
}