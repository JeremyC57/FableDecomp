// Behaviour test for 0x009AE390 CDefinitionManager::CompressDefinitionBlock, linked with the row's object: the offsets grow by their own size, offsets and definitions are written behind each other and compressed; the result goes
// to the end of the compressed data (+0x88) and its place with the first definition into the map (+0x94, marked as unsorted); the stream and the offsets are emptied.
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
#pragma comment(linker, "/alternatename:?Decompress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?CompressAsImage@CCompressorZlib@@UAEXPBXKPAXKJJJAAVCCompressionInfo@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Compress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetQuality@CACompressor@@UAEXM@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Decompress@CACompressor@@UAEXPAXK0KAAVCCompressionInfo@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Compress@CACompressor@@UAEXPAXK0KAAVCCompressionInfo@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?CompressAsImage@CACompressor@@UAEXPAXK0KJJJAAVCCompressionInfo@@@Z=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static bool g_testing = false; static char g_heap[1 << 19]; static unsigned int g_heapAt = 0; static int g_blocks = 0;            // memory without reuse: each block is given back once, and what is given back is spoiled
extern "C" void* __cdecl malloc(unsigned int n) { char* p = g_heap + g_heapAt + 16; g_heapAt += (n + 31) & ~15; if (g_heapAt > sizeof g_heap) exit(4); Put(p, -4, (long)n + 1); if (g_testing) { memset(p, 0x5a, n); ++g_blocks; } return p; }
extern "C" void __cdecl free(void* block) { char* p = (char*)block; if (!p || !g_testing) return; if (p < g_heap || p >= g_heap + g_heapAt || !AT(long, p, -4)) { Word("free?; "); return; } memset(p, 0x5b, AT(long, p, -4) - 1); Put(p, -4, 0L); --g_blocks; }
static char g_manager[0xb0], g_source[0x18]; static char g_raw[200], g_joined[4000]; static long g_rawSize, g_joinedSize, g_packed; static void* g_stream; static void* g_compressor; static long g_live;
extern "C" unsigned long __fastcall Workspace() { return 5555; }
#pragma comment(linker, "/alternatename:?GetRequiredWorkspaceSize@CCompressorZlib@@SIKXZ=@Workspace@0")
extern "C" void* __fastcall MakeBase(void* self, int, long size) { Word("compressor "); Number(size); Word("; "); g_compressor = self; ++g_live; return self; }
#pragma comment(linker, "/alternatename:??0CACompressor@@QAE@J@Z=@MakeBase@12")
extern "C" const void* g_table[];
#pragma comment(linker, "/alternatename:_g_table=??_7CCompressorZlib@@6B@")
extern "C" void __fastcall Prepare(void* self) { Word(self == g_compressor && AT(const void*, self, 0) == (const void*)g_table ? "prepare; " : "prepare?; "); }
#pragma comment(linker, "/alternatename:?Initialise@CCompressorZlib@@AAEXXZ=@Prepare@4")
extern "C" void __fastcall DropCompressor(void* self) { Word(self == g_compressor ? "drop compressor; " : "drop?; "); --g_live; }
#pragma comment(linker, "/alternatename:??1CCompressorZlib@@UAE@XZ=@DropCompressor@4")
extern "C" void* __fastcall MakeStream(void* self) { g_stream = self; g_joinedSize = 0; ++g_live; return self; }
#pragma comment(linker, "/alternatename:??0CMemoryDataOutputStream@@QAE@XZ=@MakeStream@4")
extern "C" void __fastcall DropStream(void* self) { Word(self == g_stream ? "drop stream; " : "drop?; "); --g_live; }
#pragma comment(linker, "/alternatename:??1CMemoryDataOutputStream@@UAE@XZ=@DropStream@4")
extern "C" void __fastcall Write(void* self, int, const void* data, long n) { Word(self == g_stream ? "write " : "write? "); Number(n); Word("; "); memcpy(g_joined + g_joinedSize, data, n); g_joinedSize += n; }
#pragma comment(linker, "/alternatename:?Write@CMemoryDataOutputStream@@UAEXPBXJ@Z=@Write@16")
extern "C" unsigned long __fastcall Length(const void* self) { return self == g_source ? g_rawSize : self == g_stream ? g_joinedSize : 9; }
#pragma comment(linker, "/alternatename:?GetLength@CMemoryDataOutputStream@@QBEKXZ=@Length@4")
extern "C" const void* __fastcall Peek(const void* self) { return self == g_source ? g_raw : self == g_stream ? g_joined : 0; }
#pragma comment(linker, "/alternatename:?PeekData@CMemoryDataOutputStream@@QBEPBXXZ=@Peek@4")
extern "C" void __fastcall Clear(void* self) { Word(self == g_source ? "clear; " : "clear?; "); }
#pragma comment(linker, "/alternatename:?Clear@CMemoryDataOutputStream@@QAEXXZ=@Clear@4")
extern "C" unsigned long __fastcall Pack(void* self, int, const void* data, unsigned long size, char* output, unsigned long room)
{
    bool blank = true; for (unsigned long i = 0; i < room; ++i) if (output[i]) blank = false; Word(self == g_compressor && data == g_joined && blank ? "pack " : "pack? "); Number(size); Word(" into "); Number(room); Word("; ");
    for (long k = 0; k < g_packed; ++k) output[k] = (char)(k * 5 + 1); return g_packed;
}
#pragma comment(linker, "/alternatename:?InternalCompress@CCompressorZlib@@QAEKPBXKPAXK@Z=@Pack@24")
extern "C" void __fastcall Fill(char** vector, int, char* at, unsigned int n, const char* value) { Word(vector == (char**)(g_manager + 0x88) && at == vector[1] && !*value ? "fill " : "fill? "); Number(n); Word("; "); for (; n; --n) *vector[1]++ = 0; }
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@EV?$allocator@E@std@@@std@@QAEXPAEIABE@Z=@Fill@20")
extern "C" void __fastcall CompressBlock(void* self, int, void* stream, unsigned short** offsets, unsigned long first);
typedef unsigned long Pair[2];
#pragma comment(linker, "/alternatename:@CompressBlock@20=?CompressDefinitionBlock@CDefinitionManager@@IAEXAAVCMemoryDataOutputStream@@AAV?$CArray@G@@K@Z")

int main()
{
    g_testing = true; int i; for (i = 0; i < 200; ++i) g_raw[i] = (char)(7 * i);
    for (int c = 0; c < 4; ++c) {
        static unsigned short start[3] = { 0, 40, 65530 }; int count = c & 1 ? 3 : 1; unsigned short values[4]; memcpy(values, start, 6); values[3] = 0x5a5a; unsigned short* offsets[3] = { values, values + count, values + 4 };
        g_rawSize = c & 1 ? 150 : 33; g_packed = c & 1 ? 61 : 6; char data[100]; memset(data, 0x5a, sizeof data); memset(g_manager, 0x5a, sizeof g_manager); Put(g_manager, 0x88, (void*)data); Put(g_manager, 0x8c, (void*)(data + 20)); Put(g_manager, 0x90, (void*)(data + 100));
        g_blocks = 0; Pair* map = (Pair*)malloc(16); map[0][0] = 3; map[0][1] = 4; Put(g_manager, 0x94, (void*)map); Put(g_manager, 0x98, (void*)(map + 1)); Put(g_manager, 0x9c, (void*)(map + (c & 2 ? 2 : 1))); g_manager[0xa1] = 0; g_words[0] = 0;
        Dirty(); CompressBlock(g_manager, 0, g_source, offsets, 1234); char want[200]; long size = 2 * count;
        sprintf(want, "compressor 5555; prepare; write %ld; write %ld; pack %ld into %ld; fill %ld; clear; drop stream; drop compressor; ", size, g_rawSize, size + g_rawSize, size + g_rawSize + 1024, g_packed); CHECK(strcmp(g_words, want) == 0 && !g_live && g_blocks == 1);
        for (i = 0; i < count; ++i) CHECK(((unsigned short*)g_joined)[i] == (unsigned short)(start[i] + size) && values[i] == (unsigned short)(start[i] + size)); CHECK(memcmp(g_joined + size, g_raw, g_rawSize) == 0 && offsets[0] == values && offsets[1] == values && values[3] == 0x5a5a);
        CHECK(AT(char*, g_manager, 0x88) == data && AT(char*, g_manager, 0x8c) == data + 20 + g_packed && data[19] == 0x5a && data[20 + g_packed] == 0x5a); for (i = 0; i < g_packed; ++i) CHECK(data[20 + i] == (char)(i * 5 + 1));
        Pair* now = AT(Pair*, g_manager, 0x94); CHECK((now == map) == ((c & 2) != 0) && AT(void*, g_manager, 0x98) == (void*)(now + 2) && AT(void*, g_manager, 0x9c) == (void*)(now + 2) && now[0][0] == 3 && now[0][1] == 4 && now[1][0] == 1234 && now[1][1] == 20);
        CHECK(g_manager[0xa1] == 1 && g_manager[0xa0] == 0x5a && g_manager[0xa2] == 0x5a && AT(long, g_manager, 0x84) == 0x5a5a5a5a);
    }
    puts("009ae390_TEST PASS");
    return 0;
}
