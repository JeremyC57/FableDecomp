// Behaviour test for 0x00C4C8B0: PKRACMasterObject::ReadPart(reader, block, blocks, offset, dest, size)
// It links the row's own object. Expected from the code of Fable.exe: a slave with a buffer of whole blocks is made, the reader fills the buffer; when it does not start the slave is deleted and a failure counted, else one more is sent. A finalised object (line 98) and no memory (line 105) are reported.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, "\n"); }             // what happened, one line each
static void Want(const char* what) { strcat(g_want, what); strcat(g_want, "\n"); }
static void Expect(int line) { if (strcmp(g_log, g_want)) { if (++g_fails < 4) printf("line %d: ran\n%s   expected\n%s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// the message: the text is built up here, the hook gets it (or does not, when none is set), the text is destroyed, then the program breaks
static char g_nil[] = "nil"; extern "C" { char* g_nilText = g_nil; } static char g_text[512]; static bool g_open; static char g_line[600];
extern "C" void* __fastcall AddText(void* s, const char* text) { CHECK(*(char**)s == g_nil); g_open = true; strcat(g_text, text); return s; }
extern "C" void* __fastcall AddNumber(void* s, long n) { CHECK(*(char**)s == g_nil && g_open); char b[16]; sprintf(b, "%d", (int)n); strcat(g_text, b); return s; }
extern "C" void __fastcall EndText(void* s) { CHECK(*(char**)s == g_nil && g_open); g_open = false; sprintf(g_line, "text %s", g_text); Log(g_line); g_text[0] = 0; }
static void __fastcall Hook(const char* text) { CHECK(text == g_nil && g_open); Log("hook"); }
extern "C" { void (__fastcall* g_hook)(const char*) = Hook; } static void (*g_onBreak)();
extern "C" void* __fastcall Break(void* p) { CHECK(!g_open && p); Log("break"); if (g_onBreak) g_onBreak(); return p; }
static void WantMessage(const char* file, int line, const char* text) { if (g_hook) Want("hook"); sprintf(g_line, "text %s(%d) : %s\n", file, line, text); Want(g_line); Want("break"); }
#pragma comment(linker, "/alternatename:?_afxPchNil@@3PADA=_g_nilText")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@PBD@Z=@AddText@8")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@J@Z=@AddNumber@8")
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@EndText@4")
#pragma comment(linker, "/alternatename:?g_pfnAssertHook@@3P6IXPBD@ZA=_g_hook")
#pragma comment(linker, "/alternatename:??0CDebugBreak@@QAE@XZ=@Break@4")
// the master object: +0 sent, +4 come back, +8 failures, +C callback, +10 section (18h bytes), +28 finalised, +2C context
static char g_master[0x30]; static bool g_locked;
static void Set(unsigned sent, unsigned back, unsigned failures, bool finalised) { memset(g_master, 0xAB, sizeof g_master); At<unsigned>(g_master, 0) = sent; At<unsigned>(g_master, 4) = back; At<unsigned>(g_master, 8) = failures; At<bool>(g_master, 0x28) = finalised; }
static bool Is(unsigned sent, unsigned back, unsigned failures, bool finalised) { for (int i = 0x10; i < 0x30; ++i) if (i != 0x28 && g_master[i] != (char)0xAB) return false; return At<unsigned>(g_master, 0) == sent && At<unsigned>(g_master, 4) == back && At<unsigned>(g_master, 8) == failures && At<bool>(g_master, 0x28) == finalised; }
static unsigned* g_watched; static void* g_lock;                                               // the lock logs the counter that the function changes
static void LogLock(const char* what) { char b[32]; if (g_watched) sprintf(b, "%s %u", what, *g_watched); else strcpy(b, what); Log(b); }
extern "C" void* __fastcall Lock(void* lock, void*, void* section) { CHECK(section == g_master + 0x10 && !g_locked); g_locked = true; g_lock = lock; LogLock("lock"); return lock; }
extern "C" void __fastcall Unlock(void* lock) { CHECK(lock == g_lock && g_locked); g_locked = false; LogLock("unlock"); }
#pragma comment(linker, "/alternatename:??0PKCProtectionInstance@@QAE@PAVPKCCriticalSection@@@Z=@Lock@12")
#pragma comment(linker, "/alternatename:??1PKCProtectionInstance@@QAE@XZ=@Unlock@4")
extern "C" void __fastcall Function(void* object, void*, void* reader, unsigned long block, unsigned long blocks, unsigned long offset, void* dest, unsigned long size);
#pragma comment(linker, "/alternatename:@Function@32=?ReadPart@PKRACMasterObject@@QAEXPAVCAudioFile@@KKKPAEK@Z")
// the reader: slot 1 starts the read of whole blocks, slot 2 gives the size of a block
static char g_place[0x20]; static bool g_noMemory, g_starts; static char g_dest[4]; struct Reader { void** Table; }; static Reader g_reader; extern "C" { void* g_slaveCallback; }
static void __fastcall NoSlot(void*) { CHECK(false); }
static unsigned long __fastcall BlockSize(void* p) { CHECK(p == &g_reader && g_locked); Log("block size"); return 0x800; }
static bool __fastcall Start(void* p, void*, unsigned long block, unsigned long blocks, unsigned long size, void* dest, unsigned long context, void* callback) { CHECK(p == &g_reader && g_locked && callback == &g_slaveCallback && context == (g_noMemory ? 0 : (unsigned long)g_place)); char b[96]; sprintf(b, "read block %lu count %lu size %lu to %s", block, blocks, size, dest == g_dest ? "dest" : dest == g_place + 0x10 ? "buffer" : "?"); Log(b); return g_starts; }
static void* g_readerTable[] = { (void*)NoSlot, (void*)Start, (void*)BlockSize };
extern "C" void __fastcall Sent(void* p) { CHECK(p == g_master && g_locked); Log("sent"); }
extern "C" void __fastcall Failed(void* p) { CHECK(p == g_master && g_locked); Log("failed"); }
static void* __fastcall DeleteSlave(void* p, void*, unsigned int flags) { CHECK(p == g_place && flags == 1 && g_locked); Log("delete slave"); return p; }
static void* g_slaveTable[] = { (void*)DeleteSlave, (void*)NoSlot };
void __cdecl operator delete(void*) { CHECK(false); }
void* __cdecl operator new(size_t size) { CHECK(size == 0x1C && g_locked); Log("new"); return g_noMemory ? 0 : g_place; }
extern "C" void* __fastcall MakeSlave(void* p, void*, void* owner, unsigned long count, unsigned long size, unsigned long offset, void* dest) { CHECK(p == g_place && owner == g_master && dest == g_dest && offset == 0x30 && size == 0x44); At<void*>(p, 0) = g_slaveTable; char b[64]; sprintf(b, "slave of %lu", count); Log(b); return p; }
extern "C" void* __fastcall Buffer(void* p) { CHECK(p == (g_noMemory ? 0 : g_place)); return g_place + 0x10; }
#pragma comment(linker, "/alternatename:?AddSent@PKRACMasterObject@@QAEXXZ=@Sent@4")
#pragma comment(linker, "/alternatename:?AddFailure@PKRACMasterObject@@QAEXXZ=@Failed@4")
#pragma comment(linker, "/alternatename:?g_RASlaveCallback@@3VPKRASlaveCallback@@A=_g_slaveCallback")
#pragma comment(linker, "/alternatename:??0PKRASlaveObject_Local@@QAE@PAXKKK0@Z=@MakeSlave@28")
#pragma comment(linker, "/alternatename:?GetBuffer@PKRASlaveObject_Local@@QAEPAXXZ=@Buffer@4")
int main()
{
    for (int hooked = 0; hooked < 2; ++hooked) { g_hook = hooked ? Hook : 0;
    for (int finalised = 0; finalised < 2; ++finalised) for (int noMemory = 0; noMemory < 2; ++noMemory) for (int starts = 0; starts < 2; ++starts) for (unsigned long blocks = 1; blocks < 4; ++blocks) {
        g_reader.Table = g_readerTable; g_noMemory = noMemory != 0; g_starts = starts != 0; Set(4, 2, 1, finalised != 0); memset(g_place, 0, sizeof g_place);
        Function(g_master, 0, &g_reader, 0x21, blocks, 0x30, g_dest, 0x44); char b[96]; Want("lock"); if (finalised) WantMessage(".\\PKRACMasterObject.cpp", 98, "Dependancy already finalised - this could be a dead object!");
        Want("block size"); Want("new"); if (noMemory) WantMessage(".\\PKRACMasterObject.cpp", 105, "EMEM"); else { sprintf(b, "slave of %lu", 0x800 * blocks); Want(b); }
        sprintf(b, "read block %d count %lu size %d to buffer", 0x21, blocks, 0x74); Want(b); if (starts) Want("sent"); else { if (!noMemory) Want("delete slave"); Want("failed"); }
        Want("unlock"); Expect(__LINE__); CHECK(Is(4, 2, 1, finalised != 0));
    } }
    printf(g_fails ? "00c4c8b0_TEST FAIL\n" : "00c4c8b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
