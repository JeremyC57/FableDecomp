// Behaviour test for 0x0047042A CSoundMap::TransferBinaryIn, linked with the row's object: the count and the entries of the sound map (+0: hash, first sound, last sound) and those of the map of criteria
// (+0x10: hash, a definition name that reads itself), each map sorted when it is marked as unsorted (+0x0d of the map). Read in place, and once more with a stream that never has enough in its piece.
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
static char g_map[0x24], g_stream[0x40]; static long g_data[32]; static int g_taken; static char g_sounds[12 * 8], g_names[8 * 8];
extern "C" void __fastcall ReadSplit(void* stream, int, void* to, long bytes) { Word(stream == g_stream && bytes == 4 ? "" : "read?; "); memcpy(to, g_data + g_taken++, 4); }
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@ReadSplit@16")
extern "C" void __fastcall ReadName(long* name, int, void* stream)                            // a name takes one word
{
    Word("name; "); if (stream != g_stream) Word("name?; "); long left = AT(long, g_stream, 0x14);
    if (left >= 4) { memcpy(name, AT(char*, g_stream, 0xc), 4); Put(g_stream, 0xc, AT(char*, g_stream, 0xc) + 4); Put(g_stream, 0x14, left - 4); Put(g_stream, 4, AT(long, g_stream, 4) + 4); } else *name = g_data[g_taken++];
}
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CDefString@@QAEXAAVCDataInputStream@@@Z=@ReadName@12")
extern "C" void __fastcall FillSounds(char** v, int, char* at, unsigned int n, const long* value) { Word(v == (char**)g_map && at == v[1] && !value[0] ? "sounds " : "sounds? "); Number(n); Word("; "); v[1] += 12 * n; }
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@U?$pair@KVCSoundPair@@@std@@V?$allocator@U?$pair@KVCSoundPair@@@std@@@2@@std@@QAEXPAU?$pair@KVCSoundPair@@@2@IABU32@@Z=@FillSounds@20")
extern "C" void __fastcall FillNames(char** v, int, char* at, unsigned int n, const long* value) { Word(v == (char**)(g_map + 0x10) && at == v[1] && !value[0] && value[1] == -1 ? "names " : "names? "); Number(n); Word("; "); v[1] += 8 * n; }
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@U?$pair@KVCDefString@@@std@@V?$allocator@U?$pair@KVCDefString@@@std@@@2@@std@@QAEXPAU?$pair@KVCDefString@@@2@IABU32@@Z=@FillNames@20")
extern "C" char* __fastcall CutSounds(char** v, int, char* first, char*) { Word("cut; "); v[1] = first; return first; }
#pragma comment(linker, "/alternatename:?erase@?$vector@U?$pair@KVCSoundPair@@@std@@V?$allocator@U?$pair@KVCSoundPair@@@std@@@2@@std@@QAEPAU?$pair@KVCSoundPair@@@2@PAU32@0@Z=@CutSounds@16")
extern "C" char* __fastcall CutNames(char** v, int, char* first, char*) { Word("cut; "); v[1] = first; return first; }
#pragma comment(linker, "/alternatename:?erase@?$vector@U?$pair@KVCDefString@@@std@@V?$allocator@U?$pair@KVCDefString@@@std@@@2@@std@@QAEPAU?$pair@KVCDefString@@@2@PAU32@0@Z=@CutNames@16")
static void SortMap(int map, void* first, void* last) { char** v = (char**)(g_map + 16 * map); Word(first == v[0] && last == v[1] ? "sort " : "sort? "); Number(map); Word("; "); }
class CSoundPair { long First, Last; }; class CDefString { long Index; };
template <class K, class V> class CKeyPairCompareLess { char Ascending; };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class C> void __fastcall sort(I, I, C);
template <> void __fastcall sort(pair<unsigned long, CSoundPair>* first, pair<unsigned long, CSoundPair>* last, CKeyPairCompareLess<unsigned long, CSoundPair>) { SortMap(0, first, last); }
template <> void __fastcall sort(pair<unsigned long, CDefString>* first, pair<unsigned long, CDefString>* last, CKeyPairCompareLess<unsigned long, CDefString>) { SortMap(1, first, last); }
}
extern "C" void __fastcall TransferIn(void* map, int, void* stream);
#pragma comment(linker, "/alternatename:@TransferIn@12=?TransferBinaryIn@CSoundMap@@QAEXAAVCMemoryDataInputStream@@@Z")

int main()
{
    static const long data[16] = { 3, 1001, 5, 6, 1002, 7, 8, 1003, 9, 10, 2, 2001, 55, 2002, 56, -1 };
    for (int run = 0; run < 24; ++run) {                                                                    // 0..3 in place, 4..7 never enough in the piece, 8..23 the piece ends after 0..15 words
        int split = run >= 4 && run < 8, marked = run & 3, cut = run >= 8 ? run - 8 : -1;
        memcpy(g_data, data, sizeof data); g_taken = 0; g_words[0] = 0; memset(g_map, 0x5a, sizeof g_map); memset(g_sounds, 0x5a, sizeof g_sounds); memset(g_names, 0x5a, sizeof g_names);
        Put(g_map, 0, g_sounds); Put(g_map, 4, g_sounds); Put(g_map, 8, g_sounds + sizeof g_sounds); g_map[0xd] = marked & 1;
        Put(g_map, 0x10, g_names); Put(g_map, 0x14, g_names + 8); Put(g_map, 0x18, g_names + sizeof g_names); g_map[0x1d] = marked >> 1;
        memset(g_stream, 0x5a, sizeof g_stream); Put(g_stream, 4, 40L); Put(g_stream, 0xc, (char*)g_data); Put(g_stream, 0x14, cut >= 0 ? 4L * cut : split ? 3L : (long)sizeof data); if (cut >= 0) g_taken = cut;
        Dirty(); TransferIn(g_map, 0, g_stream);
        static const char* const want[4] = { "sounds 3; names 1; name; name; ", "sounds 3; sort 0; names 1; name; name; ", "sounds 3; names 1; name; name; sort 1; ", "sounds 3; sort 0; names 1; name; name; sort 1; " };
        CHECK(strcmp(g_words, want[marked]) == 0);
        CHECK(memcmp(g_sounds, data + 1, 36) == 0 && g_sounds[36] == 0x5a && AT(char*, g_map, 4) == g_sounds + 36);
        CHECK(memcmp(g_names, data + 11, 16) == 0 && g_names[16] == 0x5a && AT(char*, g_map, 0x14) == g_names + 16 && !g_map[0xd] && !g_map[0x1d]);
        if (cut >= 0) CHECK(g_taken == 15 && AT(long, g_stream, 4) == 40 + 4 * cut && AT(char*, g_stream, 0xc) == (char*)(g_data + cut) && AT(long, g_stream, 0x14) == 0);
        else if (split) CHECK(g_taken == 15 && AT(long, g_stream, 4) == 40 && AT(char*, g_stream, 0xc) == (char*)g_data); else CHECK(!g_taken && AT(long, g_stream, 4) == 100 && AT(char*, g_stream, 0xc) == (char*)(g_data + 15) && AT(long, g_stream, 0x14) == 4);
    }
    static const long none[2] = { 0, 0 }; memcpy(g_data, none, 8); g_taken = 0; g_words[0] = 0; Put(g_map, 4, g_sounds); Put(g_map, 0x14, g_names); Put(g_stream, 0xc, (char*)g_data); Put(g_stream, 0x14, 8L);
    Dirty(); TransferIn(g_map, 0, g_stream); CHECK(strcmp(g_words, "sounds 0; names 0; ") == 0);
    static const long one[8] = { 1, 1001, 5, 6, 1, 2001, 55, -1 }; memcpy(g_data, one, sizeof one); memset(g_sounds, 0x5a, sizeof g_sounds); memset(g_names, 0x5a, sizeof g_names); g_words[0] = 0; Put(g_map, 4, g_sounds); Put(g_map, 0x14, g_names);
    Put(g_stream, 0xc, (char*)g_data); Put(g_stream, 0x14, (long)sizeof one); Dirty(); TransferIn(g_map, 0, g_stream); CHECK(strcmp(g_words, "sounds 1; names 1; name; ") == 0 && !memcmp(g_sounds, one + 1, 12) && !memcmp(g_names, one + 5, 8) && AT(long, g_stream, 0x14) == 4);
    puts("0047042a_TEST PASS");
    return 0;
}
