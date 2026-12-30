// Behaviour test for 0x00A5B650 CCachedFile::Copy, linked with the row's object: position, open mark, path, start of the buffer and its valid mark are taken over, the file is cloned (slot +0x38) into a new counted pointer, or
// let go when the other has none, and the bytes of the buffer are copied one by one behind an emptied buffer.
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
static char g_self[0x28], g_other[0x28], g_file[4], g_clone[4], g_old[4]; static bool g_new;
extern "C" void* __fastcall Assign(void* self, int, const void* from) { Word(self == g_self + 0x18 && from == g_other + 0x18 ? "path; " : "path?; "); Put(self, 0, AT(long, from, 0)); return self; }
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@Assign@12")
static void* __fastcall Clone(void* file) { Word(file == g_file ? "clone; " : "clone?; "); return g_clone; }
static void __fastcall Delete(void* file) { Word(file == g_old ? "delete; " : "delete?; "); }
void* __cdecl operator new(unsigned int n) { return malloc(n); }
void __cdecl operator delete(void* block) { free(block); }
extern "C" void __fastcall Copy(void* self, int, const void* other);
#pragma comment(linker, "/alternatename:@Copy@12=?Copy@CCachedFile@@AAEXABV1@@Z")

int main()
{
    static void* table[0x10]; for (int t = 0; t < 0x10; ++t) table[t] = (void*)UnusedSlot; table[0x38 / 4] = (void*)Clone; Put(g_file, 0, (void*)table); g_testing = true;
    for (int c = 0; c < 24; ++c) {
        int count = c & 1 ? 0 : 37; memset(g_self, 0x5a, sizeof g_self); g_blocks = 0; unsigned char* source = (unsigned char*)malloc(40); int i; for (i = 0; i < 40; ++i) source[i] = (unsigned char)(200 + 3 * i);
        char* buffer = (char*)malloc(8); Put(g_self, 0xc, (void*)buffer); Put(g_self, 0x10, (void*)(buffer + 5)); Put(g_self, 0x14, (void*)(buffer + 8)); long* counter = 0;
        if (c / 8) { counter = (long*)malloc(12); counter[0] = c / 8; counter[1] = (long)Delete; counter[2] = (long)g_old; } Put(g_self, 0x1c, c / 8 ? (void*)g_old : (void*)0); Put(g_self, 0x20, (void*)counter);
        for (i = 0; i < (int)sizeof g_other; ++i) g_other[i] = (char)(100 + i); Put(g_other, 0xc, (void*)source); Put(g_other, 0x10, (void*)(source + count)); Put(g_other, 0x1c, c & 2 ? (void*)g_file : (void*)0); g_other[0x24] = c & 4 ? 1 : 0; g_other[0x25] = c & 4 ? 0 : 1; g_words[0] = 0;
        Dirty(); Copy(g_self, 0, g_other); char want[80]; sprintf(want, "path; %s%s", c & 2 ? "clone; " : "", c / 8 == 1 ? "delete; " : ""); CHECK(strcmp(g_words, want) == 0);
        CHECK(AT(long, g_self, 4) == AT(long, g_other, 4) && AT(long, g_self, 8) == AT(long, g_other, 8) && AT(long, g_self, 0x18) == AT(long, g_other, 0x18) && g_self[0x24] == g_other[0x24] && g_self[0x25] == g_other[0x25] && AT(long, g_self, 0) == 0x5a5a5a5a && g_self[0x26] == 0x5a);
        long* now = AT(long*, g_self, 0x20); if (c & 2) CHECK(AT(void*, g_self, 0x1c) == (void*)g_clone && now && now[0] == 1 && now[1] != 0 && now[2] == (long)g_clone); else CHECK(!now && !AT(void*, g_self, 0x1c));
        if (c / 8 == 2) CHECK(counter[0] == 1); char* bytes = AT(char*, g_self, 0xc); CHECK(AT(char*, g_self, 0x10) == bytes + count && memcmp(bytes, source, count) == 0 && AT(char*, g_self, 0x14) == bytes + (count ? 64 : 8));
        CHECK(g_blocks == 2 + (c / 8 == 2) + (c & 2 ? 1 : 0));
    }
    puts("00a5b650_TEST PASS");
    return 0;
}
