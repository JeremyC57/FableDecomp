// Behaviour test for 0x0076CC00: CTCEnemy::RemoveEnemyThing(enemy)
// It links the row's own object. Expected from the code of Fable.exe: when the enemy has component 51 and the owner has component 4F, says the hero is an enemy, and the list holds the enemy: that opinion is cleared. Then, always, a pointer to the enemy is made, removed from the list at +10 and destroyed.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* component, void* edx, void* enemy);
#pragma comment(linker, "/alternatename:@Function@12=?RemoveEnemyThing@CTCEnemy@@QAEXPBVCThing@@@Z")
struct Entry { long Type; void* Component; };
static void Use(char* thing, long type) { At<unsigned long>(thing, 0x20 + (type >> 5) * 4) |= 1ul << (type & 31); }
static void Map(char* thing, Entry* first, int count) { At<Entry*>(thing, 0x44) = first; At<Entry*>(thing, 0x48) = first + count; }
static char g_enemy[0x60]; static bool g_hostile, g_found; static void* g_pointer; static void* g_nodes[3];
extern "C" bool __fastcall IsEnemy(void* opinion) { Say("ask", opinion); return g_hostile; }
#pragma comment(linker, "/alternatename:?IsHeroOpinionEnemy@CTCCreatureOpinionOfHero@@QBE_NXZ=@IsEnemy@4")
extern "C" void __fastcall SetEnemy(void* opinion, void*, bool enemy) { CHECK(!enemy); Say("clear", opinion); }
#pragma comment(linker, "/alternatename:?SetHeroOpinionEnemy@CTCCreatureOpinionOfHero@@QAEX_N@Z=@SetEnemy@12")
class CThing; template<class T> class CIntelligentPointer;                                            // enough to spell the name of std::find
namespace std {
template<class T> struct _Nonconst_traits; template<class T, class Traits> struct _List_iterator { void* Node; _List_iterator(void* node) : Node(node) { } _List_iterator(const _List_iterator& other) : Node(other.Node) { } };
template<class I, class T> I __fastcall find(I first, I last, const T& value) { strcat(g_log, "find "); CHECK((void*)value == g_enemy && first.Node == g_nodes[0] && last.Node == g_nodes); return I(g_found ? g_nodes[0] : (void*)g_nodes); }
typedef CIntelligentPointer<const CThing> P; typedef _List_iterator<P, _Nonconst_traits<P> > It; template It __fastcall find<It, const CThing*>(It, It, const CThing* const&);
}
extern "C" void* __fastcall Construct(void** p) { strcat(g_log, "make "); p[0] = 0; p[1] = 0; g_pointer = p; return p; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@Construct@4")
extern "C" void __fastcall SetItem(void** p, void*, void* item) { strcat(g_log, "set "); CHECK(p == g_pointer && p[0]); p[1] = item; }
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
static void* g_want; extern "C" void __fastcall Remove(void* list, void*, void** value) { Say("remove", list); CHECK(value == g_pointer && value[1] == g_want); }
#pragma comment(linker, "/alternatename:?remove@?$list@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@$$CBVCThing@@@@@Z=@Remove@12")
extern "C" void __fastcall Destruct(void* p) { strcat(g_log, "destroy "); CHECK(p == g_pointer); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@Destruct@4")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Unused")
void __cdecl operator delete(void*) { CHECK(false); }
int main()
{
    g_on = true;
    static Entry entries[] = { { 0x10, 0 }, { 0x4F, g_object + 0x200 }, { 0x60, 0 } }; char* owner = g_object + 0x100; g_nodes[0] = g_nodes + 1;
    for (int k = 0; k < 32; ++k) {
        bool enemy = (k & 1) != 0, hero = (k & 2) != 0, opinion = (k & 4) != 0; g_hostile = (k & 8) != 0; g_found = (k & 16) != 0;
        memset(g_object, 0, sizeof g_object); memset(g_enemy, 0, sizeof g_enemy); if (hero) Use(g_enemy, 0x51); if (opinion) Use(owner, 0x4F); Map(owner, entries, 3);
        At<void*>(g_object, 4) = owner; At<void*>(g_object, 0x10) = g_nodes; g_want = enemy ? g_enemy : 0; Function(g_object, 0, g_want);
        char want[256]; want[0] = 0; if (enemy && hero && opinion) { strcat(want, "ask@200 "); if (g_hostile) { strcat(want, "find "); if (g_found) strcat(want, "clear@200 "); } } strcat(want, "make set remove@10 destroy "); EXPECT(want);
    }
    // the key is missing from the map: the entry behind the last one is read, as Fable.exe does
    static Entry missing[] = { { 0x10, 0 }, { 0x60, 0 }, { 0x70, g_object + 0x240 } }; memset(g_object, 0, sizeof g_object); memset(g_enemy, 0, sizeof g_enemy); Use(g_enemy, 0x51); Use(owner, 0x4F); Map(owner, missing, 2);
    At<void*>(g_object, 4) = owner; At<void*>(g_object, 0x10) = g_nodes; g_want = g_enemy; g_hostile = false; Function(g_object, 0, g_enemy); EXPECT("ask@240 make set remove@10 destroy ");
    g_on = false;
    printf(g_fails ? "0076cc00_TEST FAIL\n" : "0076cc00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
