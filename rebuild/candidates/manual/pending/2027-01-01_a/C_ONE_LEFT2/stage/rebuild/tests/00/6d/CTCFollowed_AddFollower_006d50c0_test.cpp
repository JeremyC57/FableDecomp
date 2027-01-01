// Behaviour test for 0x006D50C0 CTCFollowed::AddFollower: links the row's object. A new follower joins the list of things (+0x0C), gets its icon and the map is told; a creature that is to follow by itself joins the second list (+0x10) once and is kept in the save.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@Make@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@Drop@4")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?AddEmoteIcon@CTCFollowed@@IAEXAAVCThing@@@Z=@Icon@12")
#pragma comment(linker, "/alternatename:?IsAIFollower@CTCFollowed@@QBE_NPBVCThingAICreature@@@Z=@IsCreature@12")
#pragma comment(linker, "/alternatename:?IsFollower@CTCFollowed@@QBE_NPBVCThing@@@Z=@Is@12")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_gui")
#pragma comment(linker, "/alternatename:?SetAsGameStatePersisted@CThing@@QAEX_N@Z=@Persist@12")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@Item@12")
#pragma comment(linker, "/alternatename:?UpdateMiniMapMarkers@CPlayerGui@@QAEX_N@Z=@Map@12")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z=@Push@12")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingAICreature@@@@@Z=@PushCreature@12")
#pragma comment(linker, "/alternatename:@Row@16=?AddFollower@CTCFollowed@@QAEXAAVCThing@@_N@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static char g_self[0x40], g_thing[0x100]; static bool g_follows, g_follows2; static const void *g_tableThing, *g_tableCreature;
static char g_log[64]; static int g_at; static void Say(char c) { g_log[g_at++] = c; g_log[g_at] = 0; }
struct Pointer { const void* table; const void* item; }; static char g_guiObject[4]; extern "C" { void* g_gui = g_guiObject; }
extern "C" void* __fastcall Make(Pointer* self) { self->table = self->item = 0; Say('('); return self; }
extern "C" void __fastcall Item(Pointer* self, int, const void* item) { WANT(self->table != 0 && item == g_thing); self->item = item; }
extern "C" void __fastcall Drop(Pointer* self) { WANT(self->item == g_thing); self->item = 0; Say(')'); }
extern "C" void __fastcall Push(void* self, int, const Pointer* value) { WANT(self == g_self + 0xC && value->item == g_thing); g_tableThing = value->table; Say('p'); }
extern "C" void __fastcall PushCreature(void* self, int, const Pointer* value) { WANT(self == g_self + 0x10 && value->item == g_thing); g_tableCreature = value->table; Say('a'); }
extern "C" bool __fastcall Is(const void* self, int, const void* thing) { WANT(self == g_self && thing == g_thing); Say('f'); return g_follows; }
extern "C" bool __fastcall IsCreature(const void* self, int, const void* thing) { WANT(self == g_self && thing == g_thing); Say('g'); return g_follows2; }
extern "C" void __fastcall Icon(void* self, int, void* thing) { WANT(self == g_self && thing == g_thing); Say('i'); }
extern "C" void __fastcall Map(void* self, int, unsigned long flag) { WANT(self == g_guiObject && (flag & 0xff) == 0); Say('m'); }
extern "C" void __fastcall Persist(void* self, int, unsigned long flag) { WANT(self == g_thing && (flag & 0xff) == 1); Say('s'); }
extern "C" void __fastcall Row(void* self, int, void* thing, bool creature);
int main()
{
    for (int k = 0; k < 64; ++k) {
        g_follows = k & 1; g_follows2 = k & 2; bool by = k & 4; char type = k >> 3; g_thing[0x10] = type; g_at = 0; char want[32]; strcpy(want, g_follows ? "f" : "f(p)im"); if (by && type == 1) strcat(want, g_follows2 ? "gs" : "g(a)s"); Row(g_self, 0, g_thing, by); WANT(strcmp(g_log, want) == 0);
    }
    WANT(g_tableThing != 0 && g_tableCreature != 0 && g_tableThing != g_tableCreature);
    printf(g_bad ? "006d50c0_TEST FAIL\n" : "006d50c0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
