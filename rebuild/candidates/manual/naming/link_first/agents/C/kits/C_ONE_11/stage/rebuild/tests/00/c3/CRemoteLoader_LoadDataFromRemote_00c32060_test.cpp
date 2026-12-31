// Behaviour test for 0x00C32060: CRemoteLoader::LoadDataFromRemote(offset, size, dest)
// It links the row's own object. Expected from the code of Fable.exe: the read is started with a callback that knows the mailbox and the reader; when it does not start false comes back, else the flag of the answer that the mailbox gives; the wait object is destroyed at the end.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, "\n"); }             // what happened, one line each
static void Want(const char* what) { strcat(g_want, what); strcat(g_want, "\n"); }
static void Expect(int line) { if (strcmp(g_log, g_want)) { if (++g_fails < 4) printf("line %d: ran\n%s   expected\n%s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(void* loader, void*, unsigned long offset, unsigned long size, void* dest);
#pragma comment(linker, "/alternatename:@Function@20=?LoadDataFromRemote@CRemoteLoader@@QAE_NKKPAX@Z")
static char g_reader[4]; static char* g_wait; static bool g_starts, g_answer;
extern "C" void* __fastcall Queue(void* p) { g_wait = (char*)p; Log("queue"); return p; }
extern "C" void* __fastcall Mailbox(void* p, void*, void* queue, long count) { CHECK(p == g_wait + 0x10 && queue == g_wait && count == 1); Log("mailbox"); return p; }
extern "C" void __fastcall ReplyToUser(void*, void*, bool, void*) { CHECK(false); }
extern "C" bool __fastcall ReadRemote(void* reader, void*, unsigned long offset, unsigned long size, void* dest, unsigned long context, void** callback) { CHECK(reader == g_reader && offset == 0x123 && size == 0x45 && dest == g_want && context == 0); CHECK(*(void**)callback[0] == (void*)ReplyToUser && callback[1] == g_wait + 0x10 && callback[2] == g_reader); Log("read"); return g_starts; }
extern "C" void* __fastcall Receive(void* p, void*, void* reply) { CHECK(p == g_wait + 0x10); Log("receive"); At<bool>(reply, 0) = g_answer; At<long>(reply, 4) = 0x55; return reply; }
extern "C" void __fastcall EndWait(void* p) { CHECK(p == g_wait); Log("end"); }
#pragma comment(linker, "/alternatename:??0?$PKCOneShotQueue@USFileReply@@@@QAE@XZ=@Queue@4")
#pragma comment(linker, "/alternatename:??0?$PKCMailbox@USFileReply@@@@QAE@PAV?$PKCQueue@USFileReply@@@@J@Z=@Mailbox@16")
#pragma comment(linker, "/alternatename:?ReplyToUser@CUserMailboxCallback@@UAEX_NPAX@Z=@ReplyToUser@16")
#pragma comment(linker, "/alternatename:?ReadRemote@CAudioFile@@QAE_NKKPAXKPAUIUserCallback@@@Z=@ReadRemote@28")
#pragma comment(linker, "/alternatename:?Receive@?$PKCMailbox@USFileReply@@@@QAE?AUSFileReply@@XZ=@Receive@12")
#pragma comment(linker, "/alternatename:??1CReplyMailbox@@QAE@XZ=@EndWait@4")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1PKCCriticalSection@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1PKCSemaphore@@QAE@XZ=_Unused")
int main()
{
    void* loader = g_reader;
    for (int i = 0; i < 4; ++i) { g_starts = (i & 1) != 0; g_answer = (i & 2) != 0; CHECK(Function(&loader, 0, 0x123, 0x45, g_want) == (i == 3)); Want("queue"); Want("mailbox"); Want("read"); if (g_starts) Want("receive"); Want("end"); Expect(__LINE__); }
    printf(g_fails ? "00c32060_TEST FAIL\n" : "00c32060_TEST PASS\n");
    return g_fails ? 1 : 0;
}
