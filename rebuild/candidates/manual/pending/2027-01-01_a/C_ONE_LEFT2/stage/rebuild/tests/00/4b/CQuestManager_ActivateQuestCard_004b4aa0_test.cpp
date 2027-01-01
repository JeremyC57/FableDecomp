// Behaviour test for 0x004B4AA0 CQuestManager::ActivateQuestCard: links the row's object. The objectives are cleared; a living card whose quest card can be used and has a definition starts its quest if none is between its screens in the region; then it joins the active cards (STLport's list, +0x5C), goes to limbo, is kept in the save, the place for the guild seal is emptied and the card's kind leaves the cards that can be had. The definition is held meanwhile.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=@Make@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@Drop@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@End@4")
#pragma comment(linker, "/alternatename:??BCDefString@@QBE?AVCCharString@@XZ=@Text@12")
#pragma comment(linker, "/alternatename:?ActivateQuest@CQuestManager@@QAE_NABVCCharString@@_N1@Z=@Quest@20")
#pragma comment(linker, "/alternatename:?GetDefName@CThing@@QBE?AVCDefString@@XZ=@Name@12")
#pragma comment(linker, "/alternatename:?GetRegionName@CTCQuestCard@@QBE?AVCCharString@@XZ=@Region@12")
#pragma comment(linker, "/alternatename:?IsActivatable@CTCQuestCard@@QBE_NXZ=@Ready@4")
#pragma comment(linker, "/alternatename:?IsActiveQuestBetweenQuestStartAndFinishScreensInRegion@CQuestManager@@QAE_NABVCCharString@@@Z=@Between@12")
#pragma comment(linker, "/alternatename:?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z=@Find@12")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_gui")
#pragma comment(linker, "/alternatename:?RemoveAvailableQuestCardType@CQuestManager@@QAEXABVCCharString@@@Z=@Remove@12")
#pragma comment(linker, "/alternatename:?SetAsGameStatePersisted@CThing@@QAEX_N@Z=@Persist@12")
#pragma comment(linker, "/alternatename:?SetInLimbo@CThing@@QAEX_N@Z=@Limbo@12")
#pragma comment(linker, "/alternatename:?UpdateMiniMapMarkers@CPlayerGui@@QAEX_N@Z=@Map@12")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCObjective@CQuestManager@@V?$allocator@VCObjective@CQuestManager@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z=@Push@12")
#pragma comment(linker, "/alternatename:@Row@16=?ActivateQuestCard@CQuestManager@@QAE_NPAVCThing@@_N@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static char g_self[0x100], g_card[0x100], g_quest[0x40], g_wrong[0x40], g_world[0x180]; static bool g_ready, g_starts, g_between; static unsigned long g_load;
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
struct Entry { long key; void* value; }; static Entry g_entries[3] = { { 5, g_wrong }, { 0x6C, g_quest }, { 0x70, g_wrong } };
struct Definition { void* const* table; long references; }; static Definition g_definition;
static void __fastcall Delete(Definition* self) { WANT(self == &g_definition && self->references == 0); Say('d'); }
extern "C" Entry* __fastcall Find(const void* self, int, const long* key) { WANT(self == g_card + 0x44 && *key == 0x6C); return g_entries + 1; }
extern "C" void* __fastcall Region(const void* self, int, const char** out) { WANT(self == g_quest && g_definition.references > 0); *out = "region"; Say('g'); return out; }
extern "C" bool __fastcall Between(void* self, int, const char* const* region) { WANT(self == g_self && strcmp(*region, "region") == 0); Say('b'); return g_between; }
extern "C" void __fastcall End(const char** self) { WANT(strcmp(*self, "gone") != 0); *self = "gone"; Say('.'); }
extern "C" bool __fastcall Quest(void* self, int, const void* name, unsigned long one, unsigned long load) { WANT(self == g_self && name == g_quest + 0x28 && (one & 0xff) == 1 && (load & 0xff) == g_load); Say('q'); return g_starts; }
extern "C" long* __fastcall Name(const void* self, int, long* out) { WANT(self == g_card); *out = 4711; Say('n'); return out; }
extern "C" void* __fastcall Text(const long* self, int, const char** out) { WANT(*self == 4711); *out = "kind"; Say('t'); return out; }
extern "C" void __fastcall Remove(void* self, int, const char* const* name) { WANT(self == g_self && strcmp(*name, "kind") == 0); Say('x'); }
extern "C" bool __fastcall Row(void* self, int, void* card, bool load);
int main()
{
    static void* table[2] = { (void*)Never, (void*)Delete }; g_definition.table = table; At<Entry*>(g_card, 0x44) = g_entries; At<Entry*>(g_card, 0x48) = g_entries + 3; At<void*>(g_self, 0x7C) = g_world; At<long>(g_card, 0x2C) = 0x1000;
    for (int k = 0; k < 256; ++k) {
        bool card = k & 1, dead = k & 2, def = k & 4, last = k & 64; g_ready = k & 8; g_starts = k & 16; g_between = k & 32; g_load = k >> 7; g_definition.references = last ? 0 : 3; At<void*>(g_quest, 0xC) = def ? &g_definition : 0; At<unsigned char>(g_card, 0x91) = dead ? 0xff : 0xfe; memset(g_world, 0x77, sizeof g_world); g_at = 0;
        bool asked = card && !dead && g_ready && def, good = asked && !g_between && g_starts; char want[32]; strcpy(want, !card || dead ? "c" : !asked ? "cr" : g_between ? "crgb." : !good ? "crgb.q" : "crgb.q(p)lsntx.m"); if (asked && last) strcat(want, "d");
        WANT(Row(g_self, 0, card ? g_card : 0, g_load != 0) == good); if (strcmp(g_log, want)) { printf("%d %s %s\n", k, g_log, want); ++g_bad; } WANT(g_definition.references == (last ? 0 : 3)); for (int i = 0x150; i < 0x168; i += 4) WANT(At<long>(g_world, i) == (good && i >= 0x154 && i < 0x164 ? 0 : 0x77777777)); if (g_bad) break;
    }
    printf(g_bad ? "004b4aa0_TEST FAIL\n" : "004b4aa0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
