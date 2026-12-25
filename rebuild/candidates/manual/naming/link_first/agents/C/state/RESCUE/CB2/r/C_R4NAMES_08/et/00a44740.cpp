// Behaviour test for the constructor of CSuspendableProcessMicrothread (0x00A44740); runs the row's own code: the fibre is made for this object and
// counted; without one the class CGenericException (base CExceptionBase) is thrown.
#include "../src/compiled/00/a4/CSuspendableProcessMicrothread_CSuspendableProcessMicrothread_00a44740.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_made, g_deleted; static void (*g_entry)(void*); static void* g_param; static MicroThread::MicroThreadInfo* g_answer; static int g_entered; static char g_said[64];
MicroThread::MicroThreadInfo* __fastcall MicroThread::CreateMicroThread(void (* const entry)(void*), void* const param) { ++g_made; g_entry = entry; g_param = param; return g_answer; }
void CSuspendableProcessMicrothread::ThreadEntry(void*) { ++g_entered; }
CGenericException::CGenericException(const char* text) { std::strcpy(g_said, text); }
long g_NumMicrothreads = 4; static bool g_flag; static long g_unused, g_slice;
void CBase::v00() { } void CASuspendableProcess::v00() { } void CSuspendableProcessMicrothread::v00() { }
CASuspendableProcess::CASuspendableProcess(bool terminateUsingExceptions, long unused, long timesliceLength) { g_flag = terminateUsingExceptions; g_unused = unused; g_slice = timesliceLength; }
static int Make(bool asBase)
{
    if (asBase) { try { CSuspendableProcessMicrothread process(true, 7, 9); } catch (CExceptionBase&) { return 1; } catch (...) { return -1; } return 0; }
    try { CSuspendableProcessMicrothread process(true, 7, 9); } catch (CGenericException&) { return 1; } catch (...) { return -1; }
    return 0;
}
#define CHECK(x) if (!(x)) { std::printf("00a44740 FAIL: %s\n", #x); return 1; }
int main()
{
    g_answer = reinterpret_cast<MicroThread::MicroThreadInfo*>(0x40); CSuspendableProcessMicrothread process(true, 7, 9);
    CHECK(process.PMicrothread == g_answer && g_made == 1 && g_param == &process && g_NumMicrothreads == 5);
    g_entry(0); CHECK(g_entered == 1);   // the entry is the private ThreadEntry
    CHECK(g_flag && g_unused == 7 && g_slice == 9 && g_said[0] == 0);
    g_answer = 0; CHECK(Make(false) == 1 && g_NumMicrothreads == 5 && std::strcmp(g_said, "Failed to create fibre") == 0); CHECK(Make(true) == 1);
    std::printf("00a44740_TEST PASS\n");
    return 0;
}
