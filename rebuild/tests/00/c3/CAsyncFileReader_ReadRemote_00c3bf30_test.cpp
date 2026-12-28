// Behaviour test for 0x00C3BF30: CAudioFile::ReadRemote(offset, size, dest, context, callback)
// It links the row's own object. Expected from the code of Fable.exe: nothing for size 0; aligned memory and range: one call of the block read (slot 1); else a master object: memory that is not aligned is read in one part, aligned memory in whole blocks with a part for the first and the last block that is not wholly wanted. Every byte arrives once and in its place.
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
extern "C" bool __fastcall Function(void* reader, void*, unsigned long offset, unsigned long size, void* dest, unsigned long context, void* callback);
#pragma comment(linker, "/alternatename:@Function@28=?ReadRemote@CAudioFile@@QAE_NKKPAXKPAUIUserCallback@@@Z")
// the buffer object: plain arithmetic on blocks of g_block bytes; whether the memory itself is aligned is chosen by the test
static unsigned long g_block, g_offset, g_size; static unsigned char* g_base; static bool g_memoryAligned, g_lie, g_direct, g_noMemory, g_result; static int g_buffers; static void* g_self; static char g_owner[4], g_callback[4];
static unsigned char g_disk[256], g_dest[256]; static int g_seen[256];
extern "C" void* __fastcall MakeBuffer(void* p, void*, unsigned char* base, unsigned long size, unsigned long offset, unsigned long alignment) { CHECK(alignment == g_block); g_base = base; g_size = size; g_offset = offset; ++g_buffers; return p; }
extern "C" void __fastcall EndBuffer(void*) { --g_buffers; }
extern "C" bool __fastcall MemoryAligned(void*) { return g_memoryAligned; }
extern "C" bool __fastcall RangeAligned(void*) { return g_offset % g_block == 0 && g_size % g_block == 0; }
extern "C" bool __fastcall BytesAligned(void*, void*, unsigned long bytes) { return g_lie || bytes % g_block == 0; }
extern "C" unsigned long __fastcall ToBlocks(void*, void*, unsigned long bytes) { CHECK(bytes % g_block == 0); return bytes / g_block; }
extern "C" unsigned long __fastcall Size(void*) { return g_size; }
extern "C" unsigned char* __fastcall Pointer(void*, void*, unsigned long offset) { CHECK(!offset); return g_base + offset; }
extern "C" unsigned long __fastcall Padding(void*) { return g_offset % g_block; }
extern "C" unsigned long __fastcall Blocks(void*) { return (g_offset + g_size + g_block - 1) / g_block - g_offset / g_block; }
extern "C" unsigned long __fastcall FirstBlock(void*) { return g_offset / g_block; }
extern "C" unsigned long __fastcall ToBytes(void*, void*, unsigned long count) { return count * g_block; }
extern "C" unsigned long __fastcall Alignment(void*) { return g_block; }
static void Copy(unsigned long from, unsigned char* to, unsigned long size) { CHECK(from + size <= sizeof g_disk && to >= g_dest && to + size <= g_dest + sizeof g_dest); for (unsigned long i = 0; i < size; ++i) { to[i] = g_disk[from + i]; ++g_seen[to + i - g_dest]; } }
static void __fastcall NoSlot(void*) { CHECK(false); }
static bool __fastcall Direct(void* p, void*, unsigned long block, unsigned long blocks, unsigned long size, void* dest, unsigned long context, void* callback) { CHECK(p == g_self && context == 0x99 && callback == g_callback && size == blocks * g_block); g_direct = true; Copy(block * g_block, (unsigned char*)dest, size); return g_result; }
static unsigned long __fastcall BlockSize(void* p) { CHECK(p == g_self); return g_block; }
extern "C" void* __fastcall Create(void* callback, unsigned long context) { CHECK(callback == g_callback && context == 0x99); Log("create"); return g_noMemory ? 0 : g_owner; }
extern "C" void __fastcall ReadPart(void* p, void*, void* reader, unsigned long block, unsigned long blocks, unsigned long offset, unsigned char* dest, unsigned long size) { CHECK(p == (g_noMemory ? 0 : g_owner) && reader == g_self && offset + size <= blocks * g_block && (blocks == 1 || !g_memoryAligned)); CHECK(g_lie || !g_memoryAligned || offset || size != g_block); Copy(block * g_block + offset, dest, size); Log("part"); }
extern "C" void __fastcall ReadBlocks(void* p, void*, void* reader, unsigned long block, unsigned long blocks, unsigned char* dest) { CHECK(p == (g_noMemory ? 0 : g_owner) && reader == g_self && blocks && g_memoryAligned); Copy(block * g_block, dest, blocks * g_block); Log("blocks"); }
extern "C" bool __fastcall Finalise(void* p) { CHECK(p == (g_noMemory ? 0 : g_owner)); Log("finalise"); return g_result; }
extern "C" void* __fastcall AddUnsigned(void* s, unsigned long n) { return AddNumber(s, (long)n); }
#pragma comment(linker, "/alternatename:??0CRACBuffer@@QAE@PAEKKK@Z=@MakeBuffer@24")
#pragma comment(linker, "/alternatename:??1CRACBuffer@@QAE@XZ=@EndBuffer@4")
#pragma comment(linker, "/alternatename:?IsAligned@CRACBuffer@@QBE_NXZ=@MemoryAligned@4")
#pragma comment(linker, "/alternatename:?IsRangeAligned@CRACBuffer@@QBE_NXZ=@RangeAligned@4")
#pragma comment(linker, "/alternatename:?IsAligned@CRACBuffer@@QAE_NK@Z=@BytesAligned@12")
#pragma comment(linker, "/alternatename:?CheckAlignmentOffset@CRACBuffer@@QAEKK@Z=@ToBlocks@12")
#pragma comment(linker, "/alternatename:?GetSize@CRACBuffer@@QAEKXZ=@Size@4")
#pragma comment(linker, "/alternatename:?GetPointer@CRACBuffer@@QBEPAEK@Z=@Pointer@12")
#pragma comment(linker, "/alternatename:?GetHeadPadding@CRACBuffer@@QAEKXZ=@Padding@4")
#pragma comment(linker, "/alternatename:?GetBlockCount@CRACBuffer@@QAEKXZ=@Blocks@4")
#pragma comment(linker, "/alternatename:?GetFirstBlock@CRACBuffer@@QAEKXZ=@FirstBlock@4")
#pragma comment(linker, "/alternatename:?GetAlignedSize@CRACBuffer@@QBEKK@Z=@ToBytes@12")
#pragma comment(linker, "/alternatename:?GetAlignment@CRACBuffer@@QAEKXZ=@Alignment@4")
#pragma comment(linker, "/alternatename:?Create@PKRACMasterObject@@SIPAV1@PAUIUserCallback@@K@Z=@Create@8")
#pragma comment(linker, "/alternatename:?ReadPart@PKRACMasterObject@@QAEXPAVCAudioFile@@KKKPAEK@Z=@ReadPart@32")
#pragma comment(linker, "/alternatename:?ReadBlocks@PKRACMasterObject@@QAEXPAVCAudioFile@@KKPAE@Z=@ReadBlocks@24")
#pragma comment(linker, "/alternatename:?Finalise@PKRACMasterObject@@QAE_NXZ=@Finalise@4")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@K@Z=@AddUnsigned@8")
int main()
{
    void* table[] = { (void*)NoSlot, (void*)Direct, (void*)BlockSize }; void** reader = table; g_self = &reader; int i; for (i = 0; i < 256; ++i) g_disk[i] = (unsigned char)(i * 7 + 1);
    for (g_block = 8; g_block < 33; g_block *= 2) for (unsigned long offset = 0; offset < 40; ++offset) for (unsigned long size = 0; size < 72; ++size) for (int aligned = 0; aligned < 2; ++aligned) {
        g_memoryAligned = aligned != 0; g_direct = false; g_result = ((offset ^ size) & 1) != 0; memset(g_dest, 0, sizeof g_dest); memset(g_seen, 0, sizeof g_seen); g_log[0] = 0;
        bool result = Function(&reader, 0, offset, size, g_dest + 64, 0x99, g_callback); CHECK(!g_buffers);
        if (!size) { CHECK(!result && !g_log[0] && !g_direct); continue; }
        CHECK(result == g_result); bool range = offset % g_block == 0 && size % g_block == 0; CHECK(g_direct == (aligned && range));
        for (i = 0; i < 256; ++i) CHECK(g_seen[i] == (i >= 64 && i < 64 + (int)size)); CHECK(!memcmp(g_dest + 64, g_disk + offset, size));
        // the calls of the master object: one part, or first block / whole blocks / last block
        if (!g_direct) { Want("create"); if (!aligned) Want("part"); else { unsigned long head = offset % g_block, rest = size; if (head) { Want("part"); rest -= rest < g_block - head ? rest : g_block - head; } if (rest >= g_block) Want("blocks"); if (rest % g_block) Want("part"); } Want("finalise"); }
        Expect(__LINE__);
    }
    // no memory for the master object (line 28), and a buffer object that calls 20 bytes aligned to 8 (line 88): both are reported and the reads still go out
    for (int hooked = 0; hooked < 2; ++hooked) { g_hook = hooked ? Hook : 0; g_block = 8; g_memoryAligned = true; g_result = true;
        g_noMemory = true; CHECK(Function(&reader, 0, 3, 4, g_dest + 64, 0x99, g_callback)); Want("create"); WantMessage(".\\PKCFile.cpp", 28, "EMEM"); Want("part"); Want("finalise"); Expect(__LINE__); g_noMemory = false;
        g_lie = true; CHECK(Function(&reader, 0, 8, 20, g_dest + 64, 0x99, g_callback)); Want("create"); WantMessage(".\\PKCFile.cpp", 88, "The bytes size (20) was not aligned to 8"); Want("blocks"); Want("finalise"); Expect(__LINE__); g_lie = false; }
    printf(g_fails ? "00c3bf30_TEST FAIL\n" : "00c3bf30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
