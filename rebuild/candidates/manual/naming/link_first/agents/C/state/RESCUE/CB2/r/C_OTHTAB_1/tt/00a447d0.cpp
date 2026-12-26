// Behaviour test for CSuspendableProcessMicrothread::Restart (0x00A447D0); runs the row's own code: the old fibre goes, a new one is made and the stop
// flag is cleared; without a fibre the class CGenericException (base CExceptionBase) is thrown.
#include "Z:/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_OTHTAB_1/e/00a447d0.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_made, g_deleted, g_entered; static void (*g_entry)(void*); static void* g_param; static MicroThreadInfo* g_answer; static char g_said[64];
MicroThreadInfo* __fastcall MicroThread::CreateMicroThread(void (* const entry)(void*), void* const param) { ++g_made; g_entry = entry; g_param = param; return g_answer; }
CGenericException::CGenericException(const char* text) { std::strcpy(g_said, text); }
static MicroThreadInfo* g_gone; void __fastcall MicroThread::DeleteMicroThread(MicroThreadInfo* thread) { ++g_deleted; g_gone = g_made == 0 || g_made == 1 ? thread : g_gone; }
CBaseClass::CBaseClass() { } CBaseClass::~CBaseClass() { } CBaseClassNonCopyable::CBaseClassNonCopyable() { } CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CASuspendableProcess::CASuspendableProcess(bool, long, float) { }
CASuspendableProcess::~CASuspendableProcess() { }
void CASuspendableProcess::SuspendableProcess() { }
CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool a, long b, float c) : CASuspendableProcess(a, b, c) { }
CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread() { }
void CSuspendableProcessMicrothread::RunSuspendableProcess() { }
bool CSuspendableProcessMicrothread::SuspendSuspendableProcess() { return false; }
void CSuspendableProcessMicrothread::ThreadEntry(void*) { ++g_entered; }
struct Process : CSuspendableProcessMicrothread { Process() : CSuspendableProcessMicrothread(false, 0, 0) { } };   // the constructor is protected
static int Again(CSuspendableProcessMicrothread& process, bool asBase)
{
    if (asBase) { try { process.Restart(); } catch (CExceptionBase&) { return 1; } catch (...) { return -1; } return 0; }
    try { process.Restart(); } catch (CGenericException&) { return 1; } catch (...) { return -1; }
    return 0;
}
#define CHECK(x) if (!(x)) { std::printf("00a447d0 FAIL: %s\n", #x); return 1; }
int main()
{
    Process process; process.PMicrothread = 0; process.StopRunning = true; process.Running = true;
    g_answer = reinterpret_cast<MicroThreadInfo*>(0x40);
    CHECK(Again(process, false) == 0 && g_deleted == 0 && g_made == 1 && g_param == static_cast<CSuspendableProcessMicrothread*>(&process) && process.PMicrothread == g_answer && !process.StopRunning && process.Running);
    g_entry(g_param); CHECK(g_entered == 1);   // the entry is ThreadEntry, a private member
    g_answer = reinterpret_cast<MicroThreadInfo*>(0x80);
    CHECK(Again(process, false) == 0 && g_deleted == 1 && g_gone == reinterpret_cast<MicroThreadInfo*>(0x40) && process.PMicrothread == g_answer);
    g_answer = 0; process.StopRunning = true;
    CHECK(Again(process, false) == 1 && !process.StopRunning && process.PMicrothread == 0 && std::strcmp(g_said, "Failed to create Microthread") == 0);
    CHECK(Again(process, true) == 1 && g_deleted == 2);
    std::printf("00a447d0_TEST PASS\n");
    return 0;
}
