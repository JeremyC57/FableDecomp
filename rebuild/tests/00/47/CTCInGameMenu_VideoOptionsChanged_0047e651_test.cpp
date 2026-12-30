// Behaviour test for 0x0047E651 CTCInGameMenu::VideoOptionsChanged, linked with the row's object: without the dialog (+0xb4) it is made, kept among the components (+0x58) and its button gets an action that sends event 4; an
// existing dialog gets the text of success. When it is not on its way to state 1 it is opened, the observers are put in order and the time is noted (+0xc0); then it goes to the middle of the screen.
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
namespace std { void* __fastcall __copy_trivial(const void* first, const void* last, void* to) { size_t n = (const char*)last - (const char*)first; if (n) memmove(to, first, n); return (char*)to + n; } }   // 0x00405BA0
static int g_alive, g_actions, g_manager_[2]; static void *g_managerSlots[0x10], *g_slots[0x100], *g_observerSlots[0x10]; static long g_state; static double g_time; static bool g_button, g_text, g_noParameter; extern "C" void Back() { } static float g_where[3];
extern "C" void* __fastcall MakeText(const char** self, int, const char* text, long n) { if (n != -1) Word("text?; "); *self = text; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
extern "C" void __fastcall DropText(const char** self) { *self = "gone"; --g_alive; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
struct SPart { void* Slots; void* Observer; char Name; };                                                    // a component: its class table, and that of its observer at +4
static SPart g_dialog = { g_slots, g_observerSlots, 'd' }, g_ok = { g_slots, g_observerSlots, 'o' }, g_label = { g_slots, g_observerSlots, 't' }, g_mouse = { g_slots, g_observerSlots, 'm' };
static void Of(const char* what, const void* part, int at = 0) { char name[2] = { ((const SPart*)((const char*)part - at))->Name, 0 }; Word(what); Word(name); Word("; "); }
extern "C" void* __fastcall Instance() { return g_manager_; }
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
extern "C" void* __fastcall Create(void* manager, int, const char* const* name, bool flag) { Word(manager == g_manager_ && !flag ? "create " : "create? "); Word(*name); Word("; "); return &g_dialog; }
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@Create@16")
static void __fastcall Initialise(void* part) { Of("initialise ", part); }
static void __fastcall SetYes(void* part, int, void (*back)()) { Of(back == Back ? "yes " : "yes? ", part); }
static void __fastcall SetNo(void* part, int, void (*back)()) { Of(back == Back ? "no " : "no? ", part); }
static void* __fastcall FindChild(void* part, int, const char* name) { --g_alive; Of("find ", part); if (!strcmp(name, "PC_OK_GAME_OKBUTTON")) return g_button ? &g_ok : 0; if (!strcmp(name, "PC_GAME_OPTIONS_CHANGED_TEXT")) return g_text ? &g_label : 0; Word("child?; "); return 0; }
static void __fastcall SetValue(void* part, int, const char* const* text, bool first, bool second) { Of(first && second ? "value " : "value? ", part); Word(*text); Word("; "); }
static long __fastcall StateOf(void* part) { Of("state ", part); return g_state; }
static void __fastcall ChangeState(void* part, int, long state) { Of(state == 1 ? "change " : "change? ", part); }
static void __fastcall ChangePosition(void* part, int, const float* place, float depth, bool flag) { Of(flag ? "position? " : "position ", part); g_where[0] = place[0]; g_where[1] = place[1]; g_where[2] = depth; }
static void __fastcall Add(void* manager, int, const void* observer) { Of(manager == g_manager_ ? "add " : "add? ", observer, 4); }
static void __fastcall Remove(void* manager, int, const void* observer) { Of(manager == g_manager_ ? "remove " : "remove? ", observer, 4); }
static void __fastcall Observe(void* observer, int, long event) { Of(event == 25 ? "observe " : "observe? ", observer, 4); }
static void __fastcall ObserveAll(void* observer) { Of("all ", observer, 4); }
struct SNode { SNode* Next; SNode* Previous; long* Value; }; struct SAction { long Type; SNode* Parameters; long Rest[2]; };
void* __cdecl operator new(unsigned int n) { if (n != sizeof(SAction) && n != 12) Word("size?; "); return n == 12 && g_noParameter ? 0 : malloc(n); }     // the action, its parameter
void __cdecl operator delete(void* block) { free(block); }
extern "C" void* __fastcall MakeAction(SAction* self) { self->Type = 0; self->Parameters = (SNode*)malloc(12); self->Parameters->Next = self->Parameters->Previous = self->Parameters; ++g_actions; return self; }
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@MakeAction@4")
extern "C" void* __fastcall MakePointer(void** self, int, void* action) { *self = action; return self; }
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z=@MakePointer@12")
extern "C" const void* g_parameterSlots[];
#pragma comment(linker, "/alternatename:_g_parameterSlots=??_7CActionParamSLONG@NUISystem@@6B@")
static void __fastcall AddOnClick(void* part, int, SAction* const* pointer)
{
    const SAction* a = *pointer; const SNode* n = a->Parameters->Next; Of(a->Type == 0xe7 && n != a->Parameters && n->Next == a->Parameters && n->Previous == a->Parameters && a->Parameters->Previous == n && (g_noParameter ? !n->Value : n->Value[0] == (long)g_parameterSlots && n->Value[1] == 3 && n->Value[2] == 4) ? "click " : "click? ", part);
}
extern "C" void __fastcall Release(SAction** pointer) { SAction* a = *pointer; if (a->Parameters->Next->Value) free(a->Parameters->Next->Value); free(a->Parameters->Next); free(a->Parameters); free(a); --g_actions; *pointer = 0; }
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCAction@NUISystem@@@@QAEXXZ=@Release@4")
extern "C" float __fastcall Height() { return 601.0f; }
#pragma comment(linker, "/alternatename:?GetBackBufferHeight@CUIScreenUnitConverter@NUISystem@@SIMXZ=@Height@0")
extern "C" float __fastcall Width() { return 803.0f; }
#pragma comment(linker, "/alternatename:?GetBackBufferWidth@CUIScreenUnitConverter@NUISystem@@SIMXZ=@Width@0")
extern "C" float* __fastcall Scale(const void* manager, int, float* result) { Word(manager == g_manager_ ? "" : "scale?; "); result[0] = 1.25f; result[1] = 1.5f; return result; }
#pragma comment(linker, "/alternatename:?GetUIScale@CManager@NUISystem@@QBE?AVC2DVector@@XZ=@Scale@12")
static char g_menu[0x100];
static void SetUp()
{
    int t; for (t = 0; t < 0x10; ++t) g_managerSlots[t] = g_observerSlots[t] = (void*)UnusedSlot; for (t = 0; t < 0x100; ++t) g_slots[t] = (void*)UnusedSlot; g_manager_[0] = (int)g_managerSlots; g_testing = true;
    g_managerSlots[0x24 / 4] = (void*)Add; g_managerSlots[0x14 / 4] = (void*)Remove; g_observerSlots[0xc / 4] = (void*)Observe; g_observerSlots[0x18 / 4] = (void*)ObserveAll; g_slots[0xc / 4] = (void*)FindChild; g_slots[0x7c / 4] = (void*)ChangePosition; g_slots[0xac / 4] = (void*)Initialise;
    g_slots[0xc0 / 4] = (void*)ChangeState; g_slots[0x140 / 4] = (void*)AddOnClick; g_slots[0x15c / 4] = (void*)StateOf; g_slots[0x238 / 4] = (void*)SetYes; g_slots[0x23c / 4] = (void*)SetNo; g_slots[0x244 / 4] = (void*)SetValue;
}
static void** NewMenu(int room, int dialogAt, bool there)                                                    // room: free places behind the two components of the menu
{
    memset(g_menu, 0x5a, sizeof g_menu); g_blocks = 0; g_alive = 0; g_words[0] = 0; void** parts = (void**)malloc(16); parts[0] = &g_ok; parts[1] = &g_label; Put(g_menu, 0x58, (void*)parts); Put(g_menu, 0x5c, (void*)(parts + 2)); Put(g_menu, 0x60, (void*)(parts + 2 + room));
    Put(g_menu, 0xec, (void*)&g_mouse); Put(g_menu, dialogAt, there ? (void*)&g_dialog : (void*)0); return parts;
}
static bool PartsAre(void** before, int room, bool added) { void** now = AT(void**, g_menu, 0x58); return (now == before) == (!added || room) && AT(void**, g_menu, 0x5c) == now + 2 + added && now[0] == &g_ok && now[1] == &g_label && (!added || now[2] == &g_dialog) && AT(void**, g_menu, 0x60) == now + (added && !room ? 4 : 2 + room); }
static bool Placed() { return g_where[0] == 146.5f && g_where[1] == 222.5f && g_where[2] == 0.0f && !g_alive && !g_actions && g_blocks == 1; }     // 803 / 2 - 1.25 * 204, 601 / 2 - 1.5 * 52

extern "C" double __fastcall Time() { return 1234.5; }
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=@Time@0")
#pragma comment(linker, "/alternatename:?VideoOptionsChangedConfirmed@@YIXXZ=_Back")
extern "C" void __fastcall Changed(void* menu);
#pragma comment(linker, "/alternatename:@Changed@4=?VideoOptionsChanged@CTCInGameMenu@@QAEXXZ")

int main()
{
    SetUp();
    for (int c = 0; c < 64; ++c) {
        g_noParameter = (c & 32) != 0; bool there = (c & 1) != 0; int room = c & 2 ? 1 : 0; g_button = (c & 4) != 0; g_text = (c & 8) != 0; g_state = c & 16 ? 1 : c & 8 ? 2 : 0; void** parts = NewMenu(room, 0xb4, there); Dirty(); Changed(g_menu); char want[600];
        sprintf(want, "%s%s%s%sstate d; %s%s%sposition d; ", there ? "" : "create PC_DIALOG_GAME_OPTIONS_CHANGED; initialise d; yes d; no d; ", "find d; ", there ? g_text ? "value t; TEXT_GUI_OPTIONS_CHANGED_SUCCESSFULLY; " : "" : g_button ? "click o; " : "", "", g_state == 1 ? "" : "change d; find d; ", g_state != 1 && g_button ? "add o; observe o; " : "", g_state == 1 ? "" : "remove d; add d; remove m; add m; observe m; all d; ");
        CHECK(strcmp(g_words, want) == 0 && Placed() && PartsAre(parts, room, !there) && AT(void*, g_menu, 0xb4) == &g_dialog && AT(long, g_menu, 0xb0) == 0x5a5a5a5a && AT(long, g_menu, 0xb8) == 0x5a5a5a5a);
        double untouched; memset(&untouched, 0x5a, 8); double time = AT(double, g_menu, 0xc0); CHECK(g_state == 1 ? !memcmp(&time, &untouched, 8) : time == 1234.5);
    }
    puts("0047e651_TEST PASS");
    return 0;
}
