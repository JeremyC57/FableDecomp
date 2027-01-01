// Behaviour test for 0x0096A7A0 CAIStateGroup_WhisperRetreat::IsRunnableLeaf: links the row's object. A new hit is stamped with the frame and counted; when the count reaches the number of the battle definition the count starts again, the arena centre becomes the first live thing with the script name "WhisperArenaCentre" (none when there is none) and the answer is yes. The definition is given back on both ways.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@NewPointer@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DropPointer@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasScriptName@@QBE_NABVCThing@@@Z=@HasName@12")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?FindHitEvent@CAIStateGroup_WhisperRetreat@@IAE_NXZ=@FindHit@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@DefOf@16")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@Classes@4")
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ=@Tools@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:@RetreatRow@4=?IsRunnableLeaf@CAIStateGroup_WhisperRetreat@@MAE_NXZ")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Pointer { const void* table; void* item; }; struct Node { Node* next; Node* prev; unsigned char* data; }; struct Def { void** table; long users; char rest[0x3c - 8]; long hits; };
struct Group { void* table; void** brain; char p0[0x1c - 8]; Pointer centre; char ranged[4]; long hits; long frame; };
extern "C" int __fastcall RetreatRow(Group* self);
static Group g_group; static void* g_brain[8]; static void* g_creature[0x20]; static void* g_base[8]; static void* g_basetable[16]; static void* g_deftable[2]; static Def g_def; static long g_info[2] = { 31, 0 };
static unsigned char g_thing[3][0x100]; static Node g_end; static Node* g_list = &g_end; static char g_world, g_tools, g_manager; static bool g_hit; static long g_now; static int g_texts, g_pointers, g_gone;
extern "C" {
void Never() { WANT(!"called"); }
bool __fastcall FindHit(Group* s) { WANT(s == &g_group); return g_hit; }
void* __fastcall World(Group* s) { WANT(s == &g_group); return &g_world; }
long __fastcall Frame() { return g_now; }
void* __fastcall Tools(Group* s) { WANT(s == &g_group && s->hits == 0); return &g_tools; }
Node** __fastcall Classes(void* tools) { WANT(tools == &g_tools); return &g_list; }
const char** __fastcall MakeText(const char** s, int, const char* text, long length) { WANT(length == -1); *s = text; ++g_texts; return s; }
const char** __fastcall CopyText(const char** s, int, const char* const* from) { *s = *from; ++g_texts; return s; }
void __fastcall DropText(const char** s) { *s = 0; --g_texts; }
bool __fastcall HasName(const char* const* filter, int, const unsigned char* thing) { WANT(strcmp(*filter, "WhisperArenaCentre") == 0); return thing[0] == 'c'; }
Def** __fastcall DefOf(void* manager, int, Def** out, long index) { WANT(manager == &g_manager && index == 31); *out = &g_def; ++g_def.users; return out; }
Pointer* __fastcall NewPointer(Pointer* p) { p->table = 0; p->item = 0; ++g_pointers; return p; }
void __fastcall DropPointer(Pointer* p) { p->item = 0; --g_pointers; }
void* __fastcall Item(const Pointer* p) { return p->item; }
void __fastcall SetItem(Pointer* p, int, void* item) { p->item = item; }
}
static const long* __fastcall SubDef(void* self, int, const char* const* name) { WANT(self == g_base && strcmp(*name, "CWhisperBattleDef") == 0); return g_info; }
static void __fastcall DefGone(Def* d) { WANT(d == &g_def); ++g_gone; }
static bool Run(bool hit, long hits, long needed)
{
    g_hit = hit; ++g_now; g_def.users = 1; g_def.hits = needed; g_group.hits = hits; g_group.frame = -5; g_group.centre.item = (void*)7; bool yes = (RetreatRow(&g_group) & 0xff) != 0;
    WANT(g_def.users == 1 && g_texts == 0 && g_pointers == 0 && g_gone == 0); WANT(g_group.frame == (hit ? g_now : -5)); return yes;
}
int main()
{
    g_basetable[14] = (void*)SubDef; g_base[0] = g_basetable; g_base[7] = &g_manager; g_creature[0x1c] = g_base; g_brain[6] = g_creature; g_group.brain = g_brain; g_deftable[0] = (void*)Never; g_deftable[1] = (void*)DefGone; g_def.table = g_deftable;
    static Node n[3]; for (int i = 0; i < 3; ++i) { n[i].data = g_thing[i]; n[i].next = i < 2 ? &n[i + 1] : &g_end; g_thing[i][0] = i ? 'c' : 'x'; g_thing[i][0x91] = 0x0c; } g_end.next = n;
    WANT(!Run(false, 9, 1) && g_group.hits == 9 && g_group.centre.item == (void*)7); WANT(!Run(true, 1, 3) && g_group.hits == 2 && g_group.centre.item == (void*)7);
    WANT(Run(true, 2, 3) && g_group.hits == 0 && g_group.centre.item == g_thing[1]); WANT(Run(true, 5, 3) && g_group.hits == 0);
    g_thing[1][0x91] = 0x2c; WANT(Run(true, 2, 3) && g_group.centre.item == g_thing[2]); g_thing[2][0] = 'x'; WANT(Run(true, 2, 3) && g_group.centre.item == 0);
    printf(g_bad ? "0096a7a0_TEST FAIL\n" : "0096a7a0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
