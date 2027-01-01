// Behaviour test for 0x0056BE00 CTCBoastUI::GlobalUpdate: links the row's object. A quitting screen deletes its parts, empties the list of selected lists and leaves mode 0x20; a wanted one opens when it is allowed, or, when it is open, moves the camera to the thing named BoastingCamera unless the camera stands on a point already.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??0CSnapToPoint@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@ABVCThing@@@Z=@Snap@20")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasScriptName@@QBE_NABVCThing@@@Z=@HasName@12")
#pragma comment(linker, "/alternatename:?Activate@CTCBoastUI@@QAEXXZ=@Open@4")
#pragma comment(linker, "/alternatename:?GPreviousSelected@CList@NUISystem@@1V?$list@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@A=_g_previous")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Defs@0")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@DefIndex@12")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Manager@0")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@Player@4")
#pragma comment(linker, "/alternatename:?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ=@Players@4")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_component")
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@Classes@4")
#pragma comment(linker, "/alternatename:?PushCameraMode@CGameCameraManager@@QAEXV?$CCountedPointer@VCBase@NCameraModes@@@@@Z=@Push@16")
#pragma comment(linker, "/alternatename:?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z=@RemoveMode@12")
#pragma comment(linker, "/alternatename:@UpdateRow@12=?GlobalUpdate@CTCBoastUI@@UAEX_N@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Node { Node* next; Node* prev; void* data; }; struct Object { void** vft; };
static char g_log[300]; static Node* g_head; static Object g_manager; static char g_player, g_players; static Object g_part[3]; static void* g_parts[3];
static void Say(const char* what, long n) { sprintf(g_log + strlen(g_log), "%s%ld;", what, n); }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
static void __fastcall PartGone(Object* p, int, int flag) { WANT(flag == 1); Say("part", (long)(p - g_part)); }
static void __fastcall Observers(Object* m) { WANT(m == &g_manager); Say("observers", 0); }
static void __fastcall Params(Object* m) { WANT(m == &g_manager); Say("params", 0); }
static void __fastcall Child(Object* m) { WANT(m == &g_manager && g_head->next == g_head && g_head->prev == g_head); Say("child", 0); }
static void* g_managertable[64]; static void* g_parttable[2];
static Node* Fill() { static Node head; head.next = head.prev = &head; for (int i = 0; i < 3; ++i) { Node* n = (Node*)malloc(sizeof(Node)); n->next = head.next; n->prev = &head; head.next->prev = n; head.next = n; } return &head; }
static void Setup()
{
    int i; for (i = 0; i < 64; ++i) g_managertable[i] = (void*)NotASlot;
    g_managertable[6] = (void*)Observers; g_managertable[29] = (void*)Params; g_managertable[37] = (void*)Child; g_manager.vft = g_managertable; g_parttable[0] = (void*)PartGone;
    for (i = 0; i < 3; ++i) { g_part[i].vft = g_parttable; g_parts[i] = i == 1 ? 0 : &g_part[i]; }
}
extern "C" {
Node* g_previous;
Object* __fastcall Manager() { return &g_manager; }
struct Info { long count; void (__fastcall* gone)(void*); void* data; }; struct Counted { Object* data; Info* info; };
struct Screen { void* vft; void* thing; char p0[0x10]; bool active; char p1[3]; void** first; void** last; void** room; bool quitting, allowed, wanted, later; };
static Screen g_screen; static char g_main[0x30], g_world[0x80], g_camera[0xa0], g_tools, g_defs; static Object g_mode; static long g_type, g_def[2]; static int g_texts; static Node g_things; static char g_thing[3][0xa0]; static Node* g_list = &g_things; static bool g_known;
void* g_component = g_main;
void* __fastcall Players(Screen* s) { WANT(s == &g_screen && !s->active && !s->quitting && !s->wanted); return &g_players; }
void* __fastcall Player(void* m) { WANT(m == &g_players); return &g_player; }
void __fastcall RemoveMode(void* p, int, long mode) { WANT(p == &g_player); Say("mode", mode); }
const char** __fastcall MakeText(const char** s, int, const char* text, long length) { WANT(length == -1); *s = text; ++g_texts; return s; }
const char** __fastcall CopyText(const char** s, int, const char* const* from) { *s = *from; ++g_texts; return s; }
void __fastcall DropText(const char** s) { *s = 0; --g_texts; }
Node** __fastcall Classes(void* tools) { WANT(tools == &g_tools); return &g_list; }
bool __fastcall HasName(const char* const* filter, int, const char* thing) { WANT(strcmp(*filter, "BoastingCamera") == 0); return thing[0] == 'c'; }
void* __fastcall Defs() { return &g_defs; }
long __fastcall DefIndex(void* m, int, const char* const* name) { WANT(m == &g_defs && strcmp(*name, "CAMERA_MODE_MODE_NULL") == 0); return 77; }
bool __fastcall GetDef(void* m, int, long index, long** out) { WANT(m == &g_defs && index == 77 && *out == 0); if (!g_known) return false; *out = g_def; ++g_def[1]; return true; }
Object* __fastcall Snap(Object* self, int, void* camera, long* const* def, char* point) { WANT(camera == g_camera && *def == (g_known ? g_def : 0)); Say("point", (long)(point - g_thing[0]) / 0xa0); self->vft = g_mode.vft; return self; }
void __fastcall Push(void* camera, int, Counted mode) { WANT(camera == g_camera && mode.info->count == 2 && mode.data->vft == g_mode.vft && g_texts == 0); --mode.info->count; Say("push", 0); }
void __fastcall Open(Screen* s) { WANT(s == &g_screen); Say("open", 0); }
void __fastcall UpdateRow(Screen* self, int, bool paused);
}
class CCameraModeDef; template<class T> class CDefPointer; class CDefinitionManager { public: template<class T> bool GetDef(long index, CDefPointer<const T>* out) const; };
template<> bool CDefinitionManager::GetDef<CCameraModeDef>(long index, CDefPointer<const CCameraModeDef>* out) const { return ::GetDef((void*)this, 0, index, (long**)out); }
static void __fastcall ModeGone(void* m, int, int flag) { WANT(flag == 1); Say("modegone", 0); free(m); }
static long __fastcall ModeType(Object* m) { WANT(m == &g_mode); return g_type; }
static void __fastcall DefGone(void* d) { WANT(d == g_def); Say("defgone", 0); }
static const char* Run(bool active, bool quitting, bool allowed, bool wanted) { g_screen.active = active; g_screen.quitting = quitting; g_screen.allowed = allowed; g_screen.wanted = wanted; g_log[0] = 0; UpdateRow(&g_screen, 0, false); WANT(g_texts == 0); return g_log; }
int main()
{
    Setup(); static void* mode[3] = { (void*)ModeGone, (void*)NotASlot, (void*)ModeType }; g_mode.vft = mode; static void* deftable[2] = { (void*)NotASlot, (void*)DefGone }; g_def[0] = (long)deftable;
    *(void**)(g_main + 0x24) = g_world; *(void**)(g_world + 0x20) = &g_tools; *(void**)(g_world + 0x34) = g_camera; *(void**)(g_camera + 0x98) = &g_mode;
    static Node n[3]; for (int i = 0; i < 3; ++i) { n[i].data = g_thing[i]; n[i].next = i < 2 ? &n[i + 1] : &g_things; g_thing[i][0] = i ? 'c' : 'x'; g_thing[i][0x91] = 0x0c; } g_things.next = n;
    g_head = g_previous = Fill(); g_screen.first = g_parts; g_screen.last = g_screen.room = g_parts + 3;
    WANT(strcmp(Run(true, true, true, true), "part0;part2;observers0;params0;child0;mode32;") == 0); WANT(g_screen.last == g_parts && !g_screen.active && !g_screen.quitting && !g_screen.wanted && g_screen.allowed);
    WANT(Run(false, false, true, false)[0] == 0); WANT(Run(false, false, false, true)[0] == 0); WANT(strcmp(Run(false, false, true, true), "open0;") == 0);
    g_type = 2; WANT(Run(true, false, true, true)[0] == 0); g_type = 3; g_known = true; g_def[1] = 1;
    WANT(strcmp(Run(true, false, true, true), "point1;push0;modegone0;") == 0); WANT(g_def[1] == 1);
    g_def[1] = 0; WANT(strcmp(Run(true, false, false, true), "point1;push0;modegone0;defgone0;") == 0);
    g_known = false; WANT(strcmp(Run(true, false, false, true), "point1;push0;modegone0;") == 0);
    g_thing[1][0x91] = 0x2c; WANT(strcmp(Run(true, false, false, true), "point2;push0;modegone0;") == 0); g_thing[2][0] = 'x'; WANT(Run(true, false, false, true)[0] == 0);
    printf(g_bad ? "0056be00_TEST FAIL\n" : "0056be00_TEST PASS\n");
    return g_bad ? 1 : 0;
}
