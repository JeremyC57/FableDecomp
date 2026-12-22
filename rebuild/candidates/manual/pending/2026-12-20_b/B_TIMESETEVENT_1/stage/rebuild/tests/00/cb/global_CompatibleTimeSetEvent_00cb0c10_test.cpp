// Behaviour test for 0x00CB0C10 CompatibleTimeSetEvent (DirectShow BaseClasses wxutil.cpp): the five arguments reach timeSetEvent unchanged
// and in order, one call each time, and its result comes back. Links against the row; the test supplies timeSetEvent itself, so the row's
// import slot is resolved to the recording function below and no timer is set.
#include <cstdio>
typedef void (__stdcall* LPTIMECALLBACK)(unsigned int, unsigned int, unsigned long, unsigned long, unsigned long);
unsigned int __stdcall CompatibleTimeSetEvent(unsigned int uDelay, unsigned int uResolution, LPTIMECALLBACK lpTimeProc, unsigned long dwUser,
                                              unsigned int fuEvent);

static int g_calls;
static unsigned int g_delay, g_resolution, g_event, g_result;
static unsigned long g_user;
static LPTIMECALLBACK g_proc;

extern "C" unsigned int __stdcall timeSetEvent(unsigned int uDelay, unsigned int uResolution, LPTIMECALLBACK lpTimeProc, unsigned long dwUser,
                                               unsigned int fuEvent)
{
    ++g_calls; g_delay = uDelay; g_resolution = uResolution; g_proc = lpTimeProc; g_user = dwUser; g_event = fuEvent;
    return g_result;
}

static void __stdcall Callback(unsigned int, unsigned int, unsigned long, unsigned long, unsigned long) { g_calls += 100; }

static bool Check(unsigned int delay, unsigned int resolution, LPTIMECALLBACK proc, unsigned long user, unsigned int event, unsigned int result)
{
    g_calls = 0; g_result = result;
    return CompatibleTimeSetEvent(delay, resolution, proc, user, event) == result && g_calls == 1 && g_delay == delay
        && g_resolution == resolution && g_proc == proc && g_user == user && g_event == event;
}

int main()
{
    if (!Check(200, 10, &Callback, 0x12345678UL, 0, 77) || !Check(1, 2, 0, 3, 4, 0) || !Check(0xFFFFFFFFu, 0, &Callback, 0xFFFFFFFFUL, 1, 0x80000000u)) {
        std::printf("00cb0c10_TEST FAIL\n");
        return 1;
    }
    std::printf("00cb0c10_TEST PASS\n");
    return 0;
}
