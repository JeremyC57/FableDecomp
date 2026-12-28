// Behaviour test for 0x00C4A3B0: PKCBufferedReader::Refill()
// It links the row's own object. Expected from the code of Fable.exe: the window moves until the current block has m_lookBehind blocks before it (backwards idle slots are claimed in front,
// forwards blocks are dropped behind); every idle slot after the window is claimed up to the last block of the file; each run of claimed slots, cut at slot 0, is asked for with one
// remote read, whose context is the address of the run's first slot. Faults are reported with their line, the work goes on after each.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Reader { void* Table; unsigned char* Owners; unsigned long BlockSize, Word0c, LookBehind, SlotCount; void* Source; unsigned char* Memory; unsigned long Size, FirstBlock, FirstSlot, BlockCount, Position; unsigned char Rest[0x34]; unsigned long ReadsIssued; unsigned long Last; };
static Reader g_reader; static unsigned char g_owners[8], g_memory[8 * 16]; static char g_source[4]; static unsigned int g_answers; static int g_reads, g_texts; static char g_text[256]; static bool g_hooked;
static long Rest(unsigned long position, long size) { return position + size > g_reader.Size ? (long)(g_reader.Size - position) : size; }
static void Put(char* to, const char* form, long a, long b = 0, long c = 0, long d = 0) { sprintf(to + strlen(to), form, a, b, c, d); }
extern "C" long __fastcall Available(void* p, void*, unsigned long position, long size) { CHECK(p == &g_reader); return Rest(position, size); }
extern "C" int __fastcall Read(void* p, void*, unsigned long offset, unsigned long size, unsigned char* to, unsigned char* context, void* callback)
{
    CHECK(p == g_source && callback == &g_reader); Put(g_log, "read %ld+%ld to %ld slot %ld ", offset, size, (long)(to - g_memory), (long)(context - g_owners)); return 0x100 | ((g_answers >> (g_reads++ % 8)) & 1);
}
extern "C" char g_nil[] = ""; extern "C" char* g_pNil = g_nil;
extern "C" char** __fastcall AddText(char** s, const char* text) { if (*s == g_nil) { *s = g_text; g_text[0] = 0; ++g_texts; } strcat(g_text, text); return s; }
extern "C" char** __fastcall AddNumber(char** s, long n) { CHECK(*s == g_text); Put(g_text, "%ld", n); return s; }
extern "C" void __fastcall DropText(char** s) { CHECK(*s == g_text); --g_texts; }
static void __fastcall Hook(const char* text) { CHECK(text == g_text && !strncmp(text, ".\\PKCBufferedReader.cpp(", 24) && text[strlen(text) - 1] == '\n'); Put(g_log, "hook %ld ", atoi(text + 24)); }
extern "C" void (__fastcall* g_hook)(const char*) = 0;
extern "C" void* __fastcall Break(void* p) { CHECK(g_texts == 0); Put(g_log, "stop %ld ", atoi(g_text + 24)); return p; }
#pragma comment(linker, "/alternatename:?ReadRemote@CAudioFile@@QAE_NKKPAXKPAUIUserCallback@@@Z=@Read@28")
#pragma comment(linker, "/alternatename:?GetAvailableReadSize@PKCBufferedReader@@QAEJKJ@Z=@Available@16")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@PBD@Z=@AddText@8")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@J@Z=@AddNumber@8")
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@DropText@4")
#pragma comment(linker, "/alternatename:??0CDebugBreak@@QAE@XZ=@Break@4")
#pragma comment(linker, "/alternatename:?g_pfnAssertHook@@3P6IXPBD@ZA=_g_hook")
#pragma comment(linker, "/alternatename:?_afxPchNil@@3PADA=_g_pNil")
extern "C" void __fastcall Function(void* reader);
#pragma comment(linker, "/alternatename:@Function@4=?Refill@PKCBufferedReader@@QAEXXZ")
// the expectation: the same work on a copy
static int g_asked; static Reader m; static unsigned char o[8];
static void Fault(long line) { if (g_hooked) Put(g_want, "hook %ld ", line); Put(g_want, "stop %ld ", line); }
static void Ask(long run, unsigned long offset, unsigned long bytes, long line)
{
    bytes = Rest(offset, bytes); Put(g_want, "read %ld+%ld to %ld slot %ld ", offset, bytes, run * m.BlockSize, run); ++m.ReadsIssued; if (!((g_answers >> (g_asked++ % 8)) & 1)) Fault(line);
}
static void Expect()
{
    long move = (long)(m.Position / m.BlockSize) - (long)m.LookBehind; unsigned long i, slot; if (labs(move) > (long)m.SlotCount) Fault(121);
    if (move < 0) {
        if (move < -(long)m.FirstBlock) move = -(long)m.FirstBlock;
        for (; move; ++move) { slot = (m.SlotCount + m.FirstSlot - 1) % m.SlotCount; if (o[slot] != 0xFF) break; o[slot] = 0xFE; m.FirstSlot = slot; ++m.BlockCount; m.Position += m.BlockSize; if (!m.FirstBlock) Fault(145); --m.FirstBlock; }
    } else if (move > 0) {
        unsigned long left = m.BlockCount - move; if (m.BlockCount > left) m.BlockCount = left; m.FirstSlot = (m.FirstSlot + move) % m.SlotCount; if (m.Position < m.BlockSize * move) Fault(170); m.Position -= m.BlockSize * move; m.FirstBlock += move;
    }
    unsigned long claim = m.SlotCount - m.BlockCount, blocks = (m.Size + m.BlockSize - 1) / m.BlockSize, after = blocks - (m.FirstBlock + m.BlockCount); if (claim > after) claim = after;
    for (; claim; --claim) { slot = (m.FirstSlot + m.BlockCount) % m.SlotCount; if (o[slot] != 0xFF) break; if (m.FirstBlock + m.BlockCount >= blocks) Fault(196); o[slot] = 0xFE; ++m.BlockCount; }
    long run = -1; unsigned long offset = 0, bytes = 0;
    for (i = 0; i < m.BlockCount; ++i) {
        slot = (m.FirstSlot + i) % m.SlotCount;
        if (o[slot] == 0xFE) { if (run >= 0) { if (slot) { bytes += m.BlockSize; o[slot] = o[run]; continue; } Ask(run, offset, bytes, 229); } run = slot; o[slot] = (unsigned char)slot; offset = (m.FirstBlock + i) * m.BlockSize; bytes = m.BlockSize; }
        else if (run >= 0) { Ask(run, offset, bytes, 256); run = -1; }
    }
    if (run >= 0) Ask(run, offset, bytes, 271);
}
#define NEXT(n) ((seed = seed * 1103515245 + 12345), (seed >> 16) % (n))
int main()
{
    unsigned int seed = 1; int i, seen[7] = { 0 }; static const long number[7] = { 121, 145, 170, 196, 229, 256, 271 };
    for (int turn = 0; turn < 60000; ++turn) {
        memset(&g_reader, 0xAB, sizeof g_reader); g_reader.Owners = g_owners; g_reader.Source = g_source; g_reader.Memory = g_memory; g_reader.ReadsIssued = turn;
        g_reader.BlockSize = 1 + NEXT(16); g_reader.SlotCount = 1 + NEXT(8); g_reader.LookBehind = NEXT(4); g_reader.Size = NEXT(300); g_reader.FirstBlock = NEXT(6); g_reader.FirstSlot = NEXT(g_reader.SlotCount);
        // the number of blocks behind the window never exceeds what the window holds: past that the count would wrap
        g_reader.Position = NEXT(80); long move = (long)(g_reader.Position / g_reader.BlockSize) - (long)g_reader.LookBehind; g_reader.BlockCount = NEXT(g_reader.SlotCount + 1); if (move > (long)g_reader.BlockCount) g_reader.Position = 0;
        g_hooked = NEXT(2) != 0; g_hook = g_hooked ? Hook : 0; g_answers = NEXT(4) ? 0xFF : NEXT(256);
        int busy = NEXT(4); for (i = 0; i < 8; ++i) g_owners[i] = (int)NEXT(4) < busy ? (unsigned char)NEXT(8) : 0xFF;
        m = g_reader; memcpy(o, g_owners, 8); g_log[0] = g_want[0] = 0; g_reads = g_asked = g_texts = 0; Expect(); Function(&g_reader);
        if (strcmp(g_log, g_want)) { if (++g_fails < 6) printf("turn %d: ran      %s\n   expected %s\n", turn, g_log, g_want); }
        CHECK(!memcmp(&m, &g_reader, sizeof m) && !memcmp(o, g_owners, 8)); CHECK(g_texts == 0);
        for (i = 0; i < 7; ++i) { char b[16]; sprintf(b, "stop %ld ", number[i]); if (strstr(g_want, b)) ++seen[i]; }
    }
    printf("faults seen"); for (i = 0; i < 7; ++i) printf(" %ld: %d", number[i], seen[i]); printf("\n");
    CHECK(seen[4] && seen[5] && seen[6]);
    printf(g_fails ? "00c4a3b0_TEST FAIL\n" : "00c4a3b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
