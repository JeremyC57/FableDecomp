// Behaviour test for the constructor of CSuspendableProcessMicrothread (0x00A44740); runs the row's own code: the fibre is made for this object and
// counted; without one the class CGenericException (base CExceptionBase) is thrown.
#include "../src/compiled/00/a4/CSuspendableProcessMicrothread_CSuspendableProcessMicrothread_00a44740.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_made, g_entered; static void (*g_entry)(void*); static void* g_param; static MicroThreadInfo* g_answer; static char g_said[64];
MicroThreadInfo* __fastcall MicroThread::CreateMicroThread(void (* const entry)(void*), void* const param) { ++g_made; g_entry = entry; g_param = param; return g_answer; }
void __fastcall MicroThread::DeleteMicroThread(MicroThreadInfo*) { }
CGenericException::CGenericException(const char* text) { std::strcpy(g_said, text); }
long g_NumMicrothreads = 4; static bool g_flag; static long g_unused; static float g_slice;
CBaseClass::CBaseClass() { } CBaseClass::~CBaseClass() { } CBaseClassNonCopyable::CBaseClassNonCopyable() { } CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CASuspendableProcess::CASuspendableProcess(bool terminateUsingExceptions, long unused, float timesliceLength) { g_flag = terminateUsingExceptions; g_unused = unused; g_slice = timesliceLength; }
CASuspendableProcess::~CASuspendableProcess() { }
void CASuspendableProcess::SuspendableProcess() { }
CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread() { }
void CSuspendableProcessMicrothread::RunSuspendableProcess() { }
bool CSuspendableProcessMicrothread::SuspendSuspendableProcess() { return false; }
void CSuspendableProcessMicrothread::Restart() { }
void CSuspendableProcessMicrothread::ThreadEntry(void*) { ++g_entered; }
struct Process : CSuspendableProcessMicrothread { Process(bool a, long b, float c) : CSuspendableProcessMicrothread(a, b, c) { } };   // the constructor is protected
static int Make(bool asBase)
{
    if (asBase) { try { Process process(true, 7, 9); } catch (CExceptionBase&) { return 1; } catch (...) { return -1; } return 0; }
    try { Process process(true, 7, 9); } catch (CGenericException&) { return 1; } catch (...) { return -1; }
    return 0;
}
#define CHECK(x) if (!(x)) { std::printf("00a44740 FAIL: %s\n", #x); return 1; }
int main()
{
    g_answer = reinterpret_cast<MicroThreadInfo*>(0x40); Process process(true, 7, 9);
    CHECK(process.PMicrothread == g_answer && g_made == 1 && g_param == static_cast<CSuspendableProcessMicrothread*>(&process) && g_NumMicrothreads == 5);
    g_entry(g_param); CHECK(g_entered == 1);   // the entry is ThreadEntry, a private member
    CHECK(g_flag && g_unused == 7 && g_slice == 9 && g_said[0] == 0);
    g_answer = 0; CHECK(Make(false) == 1 && g_NumMicrothreads == 5 && std::strcmp(g_said, "Failed to create fibre") == 0); CHECK(Make(true) == 1);
    std::printf("00a44740_TEST PASS\n");
    return 0;
}
