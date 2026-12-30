// Behaviour test for 0x004B4F30 CRuntimeQuestPersistence::SetQuestMasterDataPersistScript, linked with the row's object: a quest that the sorted map (+0x10) knows gets the new script; an unknown one is
// added and the map is sorted (the mark at +0x0d of the map is set for that time only). Every string that is made is destroyed.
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
struct SText { const char* Text; unsigned long Length; }; typedef SText* String; struct SInfo { String Key, Quest, Script; };
static SInfo g_items[6]; static int g_alive; static struct { char Pad[0x10]; SInfo* First; SInfo* Last; SInfo* Places; char Ascending, Unsorted, Pad2[2]; char End[4]; } g_object;
extern "C" void* __fastcall CopyMake(String* self, int, const String* from) { *self = *from; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyMake@12")
extern "C" void* __fastcall CopySet(String* self, int, const String* from) { Word("set; "); *self = *from; return self; }
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@CopySet@12")
extern "C" void __fastcall Destroy(String*) { --g_alive; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Destroy@4")
extern "C" void __fastcall PushBack(void* vector, int, const SInfo* info) { Word(vector == &g_object.First ? "add; " : "add?; "); *g_object.Last++ = *info; }
#pragma comment(linker, "/alternatename:?push_back@?$vector@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@V?$allocator@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@2@@Z=@PushBack@12")
class CCharString { void* Data; }; namespace NQuestManager { class CRuntimeQuestPersistence { public: class CPersistInfo { CCharString Quest, Script; }; }; }
template <class K, class V> class CKeyPairCompareLess { char Ascending; };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class C> void __fastcall sort(I, I, C);
typedef pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> TInfo; typedef CKeyPairCompareLess<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> TLess;
template <> void __fastcall sort(TInfo* first, TInfo* last, TLess less) { Word((SInfo*)first == g_object.First && (SInfo*)last == g_object.Last && *(char*)&less == 1 && g_object.Unsorted == 1 ? "sort; " : "sort?; "); }
}
extern "C" void __fastcall SetScript(void* self, int, const String* quest, const String* script);
#pragma comment(linker, "/alternatename:@SetScript@16=?SetQuestMasterDataPersistScript@CRuntimeQuestPersistence@NQuestManager@@QAEXABVCCharString@@0@Z")

int main()
{
    static SText b = { "Bandits", 7 }, d = { "Demon", 5 }, w = { "Wasps", 5 }, dd = { "Demon", 5 }, c = { "Cave", 4 }, z = { "Zed", 3 }, one = { "one", 3 }, two = { "two", 3 };
    static const struct { SText* Quest; int At; } cases[7] = { { &dd, 1 }, { &b, 0 }, { &w, 2 }, { &c, 3 }, { &z, 3 }, { 0, 3 }, { &d, 1 } };
    for (int i = 0; i < 7; ++i) {
        memset(&g_object, 0x5a, sizeof g_object); g_object.First = g_items; g_object.Last = g_items + 3; g_object.Places = g_items + 6; g_object.Ascending = 1; g_object.Unsorted = 0;
        SInfo start[3] = { { &b, &b, &one }, { &d, &d, &one }, { &w, &w, &one } }; memcpy(g_items, start, sizeof start); memset(g_items + 3, 0, 3 * sizeof(SInfo)); g_words[0] = 0; g_alive = 0;
        String quest = cases[i].Quest, script = &two; Dirty(); SetScript(&g_object, 0, &quest, &script); int at = cases[i].At;
        CHECK(strcmp(g_words, at < 3 ? "set; set; " : "add; sort; ") == 0 && g_alive == 0 && g_object.Unsorted == 0 && g_object.Last == g_items + (at < 3 ? 3 : 4));
        for (int k = 0; k < 3; ++k) CHECK(g_items[k].Key == start[k].Key && g_items[k].Quest == (k == at ? quest : start[k].Quest) && g_items[k].Script == (k == at ? &two : &one));
        if (at == 3) CHECK(g_items[3].Key == quest && g_items[3].Quest == quest && g_items[3].Script == &two);
    }
    puts("004b4f30_TEST PASS");
    return 0;
}
