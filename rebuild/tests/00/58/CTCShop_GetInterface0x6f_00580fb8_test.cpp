// Behaviour test for 0x00580FB8 CThing::PeekTC<const CTCInventoryAbilities>, linked with the row's object: the lookup asks the bit set (+0x20) for type 111 (TCI_HERO_ABILITIES) and, when it is set, the sorted map (+0x44) for that type;
// it hands out the entry found, or the end entry's value when the map gives the end or a larger type; without the bit nothing is written.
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
struct SEntry { long Type; void* Component; };
static char g_thing[0xc0]; static SEntry g_map[5] = { { 110, "before" }, { 111, "wanted" }, { 112, "next" }, { 500, "last" }, { 900, "end" } };
static bool g_present; static int g_first, g_last;
extern "C" bool __fastcall Test(const void* bits, int, unsigned int bit) { Word((const char*)bits == g_thing + 0x20 ? "test " : "test? "); Number(bit); Word("; "); return g_present; }
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@Test@12")
extern "C" const SEntry* __fastcall Lower(const void* map, int, const long* type)                          // the first entry that is not smaller; the row's object may bring its own
{
    const SEntry* at = AT(const SEntry*, map, 0); const SEntry* end = AT(const SEntry*, map, 4); while (at != end && at->Type < *type) ++at; return at;
}
#pragma comment(linker, "/alternatename:?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z=@Lower@12")
extern "C" bool __fastcall Look(const void* thing, int, void** out);
#pragma comment(linker, "/alternatename:@Look@12=??$PeekTC@$$CBVCTCInventoryAbilities@@@CThing@@QBE_NPAPBVCTCInventoryAbilities@@@Z")

int main()
{
    memset(g_thing, 0x5a, sizeof g_thing);
    static const struct { bool Present; int First, Last; const char* Found; } cases[6] = { { true, 0, 4, "wanted" }, { true, 2, 4, "end" }, { true, 0, 1, "wanted" }, { true, 1, 2, "wanted" }, { false, 0, 4, "untouched" }, { true, 3, 3, "last" } };
    for (int i = 0; i < 6; ++i) {                                                       // the map: entries First to Last - 1, entry Last is the end
        void* found = (void*)"untouched"; g_present = cases[i].Present; g_words[0] = 0; Put(g_thing, 0x44, g_map + cases[i].First); Put(g_thing, 0x48, g_map + cases[i].Last);
        Dirty(); CHECK(Look(g_thing, 0, &found) == cases[i].Present);
        CHECK(strcmp((const char*)found, cases[i].Found) == 0);
        CHECK(strcmp(g_words, "test 111; ") == 0);
    }
    puts("00580fb8_TEST PASS");
    return 0;
}
