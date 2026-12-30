// Behaviour test for 0x005C19A3 CPersistTraits<NInventory::CItem>::TransferBinaryIn, linked with the row's object: an item with its own data (the list of augmentations by name, two counters, the trophy record, the quest mark and
// its counter) and one without, read in place and through the slow way; the names become definitions, empty and NULL ones stay 0. Every string and every block of memory is given back.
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
static char g_stream[0x40], g_defs[4], g_item[4]; static char g_bytes[256], g_chunk[256]; static int g_size, g_at, g_alive, g_name; static bool g_split; static void* g_made;
static int Offset() { return (int)(AT(char*, g_stream, 0xc) - g_chunk); }
extern "C" void __fastcall ReadSplit(void* stream, int, void* to, long bytes)                               // goes on behind the end of the piece; the piece is used up then
{
    Word(stream == g_stream && AT(long, g_stream, 0x14) < bytes ? "" : "read?; "); if (!g_split) { g_split = true; g_at = Offset(); } Put(g_stream, 0x14, 0L); memcpy(to, g_bytes + Offset(), bytes); Put(g_stream, 0xc, AT(char*, g_stream, 0xc) + bytes);
}
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@ReadSplit@16")
static const char* g_names[8];
extern "C" const char** __fastcall ReadText(void* stream, int, const char** result, unsigned long length) { *result = g_names[g_name++]; Word(stream == g_stream && length == strlen(*result) ? "" : "text?; "); ++g_alive; return result; }
#pragma comment(linker, "/alternatename:?ReadString@CDataInputStream@@QAE?AVCCharString@@K@Z=@ReadText@16")
extern "C" void __fastcall DropText(const char** self) { *self = "gone"; --g_alive; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
extern "C" bool __fastcall Differs(const char* const* self, int, const char* text) { return strcmp(*self, text) != 0; }
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=@Differs@12")
extern "C" void* __fastcall Definitions() { return g_defs; }
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Definitions@0")
extern "C" long __fastcall IndexOf(const void* defs, int, const char* const* name) { Word(defs == g_defs ? "" : "defs?; "); return (*name)[0] * 100 + (*name)[1]; }
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@IndexOf@12")
extern "C" void __fastcall Fill(long** vector, int, long* at, unsigned int n, const long* value) { if (at || vector[0] || vector[1] || vector[2] || *value) Word("fill?; "); vector[0] = (long*)malloc(4 * n + 4); vector[1] = vector[2] = vector[0] + n; for (unsigned int i = 0; i < n; ++i) vector[0][i] = 0; }
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@JV?$allocator@J@std@@@std@@QAEXPAJIABJ@Z=@Fill@20")
struct SData { long* First; long* Last; long* Places; long Kills, Time, Trophy; unsigned char Quest; char Pad[3]; long Count; };
extern "C" void* __fastcall MakeItem(void* self, int, long type, long number, const SData* data, long price)
{
    Word("item "); Number(type); Word(" "); Number(number); Word(" "); Number(price); if (data) { Word(" data"); for (const long* a = data->First; a != data->Last; ++a) { Word(" "); Number(*a); } Word(" | "); Number(data->Kills); Word(" "); Number(data->Time); Word(" "); Number(data->Trophy); Word(" "); Number(data->Quest); Word(" "); Number(data->Count); }
    Word("; "); g_made = self; return self;
}
#pragma comment(linker, "/alternatename:??0CItem@NInventory@@QAE@JJPBVCPerItemData@1@J@Z=@MakeItem@24")
extern "C" void* __fastcall Assign(void* self, int, const void* from) { Word(self == g_item && from == g_made ? "assign; " : "assign?; "); return self; }
#pragma comment(linker, "/alternatename:??4CItem@NInventory@@QAEAAV01@ABV01@@Z=@Assign@12")
extern "C" void __fastcall Release(void* pointer) { Word(pointer == (char*)g_made + 8 ? "release; " : "release?; "); }
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCPerItemData@NInventory@@@@QAEXXZ=@Release@4")
extern "C" void __fastcall TransferIn(void* traits, int, void* stream, void* item);
#pragma comment(linker, "/alternatename:@TransferIn@16=?TransferBinaryIn@?$CPersistTraits@VCItem@NInventory@@@@QAEXAAVCMemoryDataInputStream@@AAVCItem@NInventory@@@Z")
static void AddByte(char c) { g_bytes[g_size++] = c; }
static void AddLong(long n) { Put(g_bytes, g_size, n); g_size += 4; }

int main()
{
    g_testing = true; unsigned int heap = g_heapAt; static const char* const names[4] = { "Ab", "", "NULL", "Cd" };
    for (int c = 0; c < 16; ++c) for (int piece = 0; piece <= (c & 1 ? 70 : 0); ++piece) {                  // even: everything in one piece, up to the last byte of the 2 GB; odd: a piece of every length
        g_split = false; bool own = (c & 2) != 0; int count = c & 4 ? 4 : 0; g_size = g_at = g_name = g_alive = g_blocks = 0; g_heapAt = heap; int n = 0, i; memset(g_bytes, 0x5a, sizeof g_bytes);
        AddByte(own ? 3 : 0); if (own) { AddLong(count); for (i = 0; i < count; ++i) { AddLong(strlen(names[i])); g_names[n++] = names[i]; } AddLong(11); AddLong(12); AddLong(13); AddByte(c & 8 ? 2 : 0); AddLong(14); }
        AddLong(3); g_names[n++] = "Xyz"; AddLong(21); AddLong(22); memset(g_stream, 0x5a, sizeof g_stream); long start = c & 1 ? 500 : 0x7fffffff - g_size; Put(g_stream, 4, start); memset(g_chunk, 0x77, sizeof g_chunk); memcpy(g_chunk, g_bytes, c & 1 ? piece : g_size); Put(g_stream, 0xc, (void*)g_chunk); Put(g_stream, 0x14, c & 1 ? (long)piece : (long)g_size); g_words[0] = 0;
        Dirty(); TransferIn(0, 0, g_stream, g_item); char want[200], data[120] = ""; if (own) sprintf(data, " data%s | 11 12 13 %d 14", count ? " 6598 0 0 6800" : "", c & 8 ? 1 : 0);
        sprintf(want, "item 8921 21 22%s; assign; release; ", data); CHECK(strcmp(g_words, want) == 0 && !g_alive && !g_blocks && g_name == n && Offset() == g_size);
        CHECK(AT(long, g_stream, 0x14) == (g_split || piece < g_size ? 0 : piece - g_size) && g_split == (c & 1 && piece < g_size) && AT(long, g_stream, 4) == start + (g_split ? g_at : g_size) && AT(long, g_stream, 8) == 0x5a5a5a5a && AT(long, g_stream, 0x10) == 0x5a5a5a5a);
    }
    puts("005c19a3_TEST PASS");
    return 0;
}
