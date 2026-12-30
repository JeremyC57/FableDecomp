// Behaviour test for 0x00A3AD20 CCompressorZlib::Compress into an array, linked with the row's object: the array gets room for twice the bytes and 13 more, the compressor (slot +0x14) fills it, then it is cut to the size
// that came out. When the room would not fit into 31 bits, nothing happens and the answer is 0.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static bool g_testing = false; static char g_heap[1 << 19]; static unsigned int g_heapAt = 0; static int g_blocks = 0;            // memory without reuse: each block is given back once, and what is given back is spoiled
extern "C" void* __cdecl malloc(unsigned int n) { char* p = g_heap + g_heapAt + 16; g_heapAt += (n + 31) & ~15; if (g_heapAt > sizeof g_heap) exit(4); Put(p, -4, (long)n + 1); if (g_testing) { memset(p, 0x5a, n); ++g_blocks; } return p; }
extern "C" void __cdecl free(void* block) { char* p = (char*)block; if (!p || !g_testing) return; if (p < g_heap || p >= g_heap + g_heapAt || !AT(long, p, -4)) { Word("free?; "); return; } memset(p, 0x5b, AT(long, p, -4) - 1); Put(p, -4, 0L); --g_blocks; }
static char g_compressor[4], g_data[4], g_room[4]; static char* g_output[3]; static bool g_empty; static long g_size;
extern "C" void __fastcall Resize(void* array, int, unsigned int n, const unsigned char* value) { Word(array == g_output && *value == 0 ? "room " : "room? "); Number(n); Word("; "); g_output[0] = g_room; g_output[1] = g_room + (g_empty ? 0 : 4); }
#pragma comment(linker, "/alternatename:?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXIABE@Z=@Resize@16")
static void __fastcall Pack(void* self, int, const void* data, unsigned long size, void* output, unsigned long room, long* info)
{
    Word(self == g_compressor && data == g_data && output == (g_empty ? (void*)g_output : (void*)g_room) ? "pack " : "pack? "); Number(size); Word(" into "); Number(room); Word("; "); info[1] = g_size;
}
extern "C" long __fastcall Compress(void* self, int, const void* data, long count, long size, void* array);
#pragma comment(linker, "/alternatename:@Compress@24=?Compress@CCompressorZlib@@QAEJPBXJJAAV?$CArray@E@@@Z")

int main()
{
    static void* table[8]; for (int t = 0; t < 8; ++t) table[t] = (void*)UnusedSlot; table[5] = (void*)Pack; Put(g_compressor, 0, (void*)table);
    g_size = 77; Dirty(); CHECK(Compress(g_compressor, 0, g_data, 25, 4, g_output) == 77 && strcmp(g_words, "room 213; pack 100 into 213; room 77; ") == 0);
    g_empty = true; g_size = 0; g_words[0] = 0; Dirty(); CHECK(Compress(g_compressor, 0, g_data, 0, 4, g_output) == 0 && strcmp(g_words, "room 13; pack 0 into 13; room 0; ") == 0); g_empty = false; g_size = 5;
    static const struct { long Count, Size; const char* Want; } cases[8] = { { 0x3ffffff9, 1, "room 2147483647; pack 1073741817 into 2147483647; room 5; " }, { 0x3ffffffa, 1, "" }, { 0x10000, 0x10000, "" }, { 0x40000000, 4, "" }, { -7, 1, "" }, { -6, 1, "room 1; pack -6 into 1; room 5; " }, { -3, 2, "room 1; pack -6 into 1; room 5; " }, { 0x7fffffff, 0x7fffffff, "" } };
    for (int i = 0; i < 8; ++i) { g_words[0] = 0; Dirty(); CHECK(Compress(g_compressor, 0, g_data, cases[i].Count, cases[i].Size, g_output) == (*cases[i].Want ? 5 : 0) && strcmp(g_words, cases[i].Want) == 0); }
    puts("00a3ad20_TEST PASS");
    return 0;
}
