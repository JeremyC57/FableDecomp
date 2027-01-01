// Behaviour test for 0x004B1590 CQuestManager::ActivateFeatCard: links the row's object. The objectives are cleared; a living card with a quest card that can be used and whose feat starts joins the active cards (STLport's list, +0x5C), goes to limbo, is kept in the save and leaves the cards that can be had (+0x58).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=@Make@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@Drop@4")
#pragma comment(linker, "/alternatename:?ActivateFeat@CQuestManager@@QAE_NJ@Z=@Feat@12")
#pragma comment(linker, "/alternatename:?IsActivatable@CTCQuestCard@@QBE_NXZ=@Ready@4")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_gui")
#pragma comment(linker, "/alternatename:?SetAsGameStatePersisted@CThing@@QAEX_N@Z=@Persist@12")
#pragma comment(linker, "/alternatename:?SetInLimbo@CThing@@QAEX_N@Z=@Limbo@12")
#pragma comment(linker, "/alternatename:?UpdateMiniMapMarkers@CPlayerGui@@QAEX_N@Z=@Map@12")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCObjective@CQuestManager@@V?$allocator@VCObjective@CQuestManager@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z=@Push@12")
#pragma comment(linker, "/alternatename:@Row@12=?ActivateFeatCard@CQuestManager@@QAE_NPAVCThing@@@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x100], g_card[0x100], g_quest[0x40], g_wrong[0x40]; static bool g_ready, g_starts;
static char g_log[64]; static int g_at; static void Say(char c) { g_log[g_at++] = c; g_log[g_at] = 0; }
struct Pointer { const void* table; const void* item; };
extern "C" void* __fastcall Make(Pointer* self, int, const void* thing) { self->item = thing; Say('('); return self; }
extern "C" void __fastcall Drop(Pointer* self) { WANT(self->item == g_card); self->item = 0; Say(')'); }
extern "C" void __fastcall Push(void* self, int, const Pointer* value) { WANT(self == g_self + 0x5C && value->item == g_card); Say('p'); }
extern "C" void __fastcall Limbo(void* self, int, unsigned long flag) { WANT(self == g_card && (flag & 0xff) == 1); Say('l'); }
extern "C" void __fastcall Persist(void* self, int, unsigned long flag) { WANT(self == g_card && (flag & 0xff) == 1); Say('s'); }
static char g_guiObject[4]; extern "C" { void* g_gui = g_guiObject; } extern "C" void __fastcall Map(void* self, int, unsigned long flag) { WANT(self == g_guiObject && (flag & 0xff) == 0); Say('m'); }
extern "C" void __fastcall Clear(void* self) { WANT(self == g_self + 0x74); Say('c'); }
extern "C" bool __fastcall Ready(const void* self) { WANT(self == g_quest); Say('r'); return g_ready; }
extern "C" bool __fastcall Feat(void* self, int, long feat) { WANT(self == g_self && feat == 77); Say('f'); return g_starts; }
class CIsQuestCardWithFeatIndex { public: long index; }; class CQuestManager { public: class CQuestCard; }; namespace std { template<class T> class allocator; template<class T, class A> class list { public: template<class P> void remove_if(P); }; }
typedef std::list<CQuestManager::CQuestCard, std::allocator<CQuestManager::CQuestCard> > Cards; template<> template<> void Cards::remove_if<CIsQuestCardWithFeatIndex>(CIsQuestCardWithFeatIndex what) { WANT((void*)this == g_self + 0x58 && what.index == 77); Say('x'); }
struct Entry { long key; void* value; };
extern "C" bool __fastcall Row(void* self, int, void* card);
int main()
{
    static Entry entries[3] = { { 5, g_wrong }, { 0x6C, g_quest }, { 0x70, g_wrong } }; At<long>(g_quest, 0x14) = 77; At<Entry*>(g_card, 0x44) = entries; At<Entry*>(g_card, 0x48) = entries + 3; At<Entry*>(g_card, 0x4C) = entries + 3;
    for (int k = 0; k < 32; ++k) {
        bool card = k & 1, dead = k & 2, has = k & 4; g_ready = k & 8; g_starts = k & 16; At<long>(g_card, 0x20 + 12) = has ? 0x1000 : ~0x1000; At<unsigned char>(g_card, 0x91) = dead ? 0xff : 0xfe; g_self[0x8F] = 0; g_at = 0;
        bool good = card && !dead && has && g_ready && g_starts; WANT(Row(g_self, 0, card ? g_card : 0) == good); WANT(strcmp(g_log, good ? "crf(p)lsxm" : !card || dead || !has ? "c" : !g_ready ? "cr" : "crf") == 0); WANT(g_self[0x8F] == good);
    }
    printf(g_bad ? "004b1590_TEST FAIL\n" : "004b1590_TEST PASS\n");
    return g_bad ? 1 : 0;
}
