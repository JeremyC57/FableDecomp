// Behaviour test for 0x009E9420 CMemoryFile::OpenFromFile: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXIABE@Z=@resize@16")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@destroy@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@assign@12")
#pragma comment(linker, "/alternatename:@row@20=?OpenFromFile@CMemoryFile@@QAEXAAVCAFile@@JPAVCASuspendableProcess@@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
struct File { void** vptr; }; static File g_file; static unsigned char g_memory[0x24], g_data[4]; static int g_step, g_bad; static unsigned g_block, g_size; static long g_length; static long* g_temp;
extern "C" long* __fastcall assign(long* t, void*, const long* from) { if (g_step++ != 1 || t != (long*)(g_memory + 0x20) || from != g_temp || *from != 4711) ++g_bad; *t = *from; return t; }
extern "C" void __fastcall destroy(long* t) { if (g_step++ != 2 || t != g_temp) ++g_bad; }
extern "C" void __fastcall resize(unsigned char** t, void*, unsigned n, const unsigned char* x) { if (g_step++ != 4 || (unsigned char*)t != g_memory + 0x10 || *x != 0) ++g_bad; g_size = n; t[0] = g_data; }
static long* __fastcall Pathname(File* t, void*, long* result) { if (g_step++ != 0 || t != &g_file) ++g_bad; g_temp = result; *result = 4711; return result; }
static unsigned __fastcall BlockSize(File* t) { if (g_step++ != 3 || t != &g_file) ++g_bad; return g_block; }
static void __fastcall Read(File* t, void*, void* to, long length, void* process) { if (g_step++ != 5 || t != &g_file || to != g_data || length != g_length || process != (void*)0x7777) ++g_bad; }
extern "C" void __fastcall row(void* t, void*, File* file, long length, void* process);

int main()
{
    static const long lengths[] = { 0, 1, 511, 512, 513, 2048, 4095, 100000 }; static const unsigned blocks[] = { 1, 7, 512, 2048 };
    void* table[14]; memset(table, 0, sizeof table); table[3] = (void*)Read; table[11] = (void*)Pathname; table[13] = (void*)BlockSize; g_file.vptr = table;
    for (int i = 0; i < 8; ++i) for (int b = 0; b < 4; ++b) {
        ++g_case;
        unsigned char was[0x24]; memset(g_memory, 0x44, sizeof g_memory); g_length = lengths[i]; g_block = blocks[b]; g_step = g_bad = 0; memcpy(was, g_memory, sizeof was);
        row(g_memory, 0, &g_file, g_length, (void*)0x7777);
        unsigned want = 0; while (want < (unsigned)g_length) want += g_block;
        CHECK(g_bad == 0 && g_step == 6 && g_size == want);
        *(long*)(was + 8) = 0; *(long*)(was + 0xC) = g_length; *(unsigned char**)(was + 0x10) = g_data; was[0x1C] = 1; *(long*)(was + 0x20) = 4711; CHECK(memcmp(was, g_memory, sizeof was) == 0);
    }
    puts("009e9420_TEST PASS");
    return 0;
}
