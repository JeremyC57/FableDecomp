// Behaviour test for 0x00A3ADD0: CCompressorZlib::InternalCompress(source, size, array) -- compresses into the array and leaves it at the length that came out
// Room for size + size / 100 + 16 bytes, filled with 0; a source that would need more than 32 bits is refused; an array that stays empty is passed by its own address, as Fable.exe does.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" unsigned long __fastcall Function(void* compressor, void* edx, const void* source, unsigned long size, char** array);
#pragma comment(linker, "/alternatename:@Function@20=?InternalCompress@CCompressorZlib@@QAEKPBXKAAV?$CArray@E@@@Z")
static char g_compressor[4], g_source[4]; static char* g_array[3]; static unsigned long g_size, g_room, g_out; static int g_resized; static bool g_empty; static char* const Memory = (char*)0x01000000;
extern "C" void __fastcall Resize(void* array, void*, unsigned int size, const unsigned char* value)
{
    Log("resize"); CHECK(array == g_array && *value == 0 && size == (g_resized ? g_out : g_room)); ++g_resized; g_array[0] = Memory; g_array[1] = Memory + (g_empty ? 0 : size);
}
extern "C" unsigned long __fastcall Compress(void* compressor, void*, const void* source, unsigned long size, void* to, unsigned long room)
{
    Log("compress"); CHECK(compressor == g_compressor && source == g_source && size == g_size && to == (g_empty ? (void*)g_array : (void*)Memory) && room == (g_empty ? 0 : g_room)); return g_out;
}
extern "C" void __fastcall Deallocate(void* array) { Log("shrink"); CHECK(array == g_array && g_resized == 2); }
#pragma comment(linker, "/alternatename:?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXIABE@Z=@Resize@16")
#pragma comment(linker, "/alternatename:?InternalCompress@CCompressorZlib@@QAEKPBXKPAXK@Z=@Compress@24")
#pragma comment(linker, "/alternatename:?DeallocateUnusedMemory@?$CArray@E@@QAEXXZ=@Deallocate@4")
int main()
{
    static const unsigned long sizes[] = { 0, 1, 99, 100, 101, 12345, 0x10000000, 0xFD7720DF, 0xFD7720E2, 0xFD7720E3, 0xFD7720E4, 0xFD7720E5, 0xFD7720E7, 0xFFFFFFEF, 0xFFFFFFF0, 0xFFFFFFFF }; int refused = 0;
    for (int i = 0; i < (int)(sizeof sizes / sizeof *sizes); ++i) for (int k = 0; k < 2; ++k) {
        g_size = sizes[i]; g_empty = k != 0; g_out = 500 + i; g_resized = 0; g_array[0] = g_array[1] = g_array[2] = 0; unsigned __int64 room = (unsigned __int64)g_size + g_size / 100 + 16; g_room = (unsigned long)room; bool fits = room <= 0xFFFFFFFF; refused += !fits;
        CHECK(Function(g_compressor, 0, g_source, g_size, g_array) == (fits ? g_out : 0)); EXPECT(fits ? "resize compress resize shrink " : ""); if (!fits) CHECK(!g_array[0]);
    }
    CHECK(refused > 2 && refused < 20);
    printf(g_fails ? "00a3add0_TEST FAIL\n" : "00a3add0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
