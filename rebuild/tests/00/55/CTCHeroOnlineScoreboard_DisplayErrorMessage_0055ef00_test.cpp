// ---- the deleter of an action, on the row's own object ----------------------------------------------------------------------------------
// The row makes a CCountedPointer<CAction>. Its count block holds the address of CCountedPointer<CAction>::DeleteData, 0x00429F43 in Fable.exe,
// which runs ~CAction 0x0053FD00 (every parameter whose type is not COMPONENT (1) is deleted, then both lists are emptied) and gives the action
// back. The test lets the row's function run, takes the count block that it made, fills the action and calls the deleter that stands in the block.
// An object that brings a DeleteData of its own uses that one.
// The body of ~CAction is the source of row 0x0053FD00 itself. It stands in a namespace of its own, because the models below have the same names.
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <new>
namespace of_0053fd00 {
#include "../src/compiled/00/53/CAction_CAction_0053fd00.cpp"
}
#pragma optimize("", on)
struct UINode { UINode* Next; UINode* Prev; void* Data; };
struct UIParam { void** VTable; long Type; int Deleted, FlagsBad; };
struct UIAction { long ActionType; UINode* Params; UINode* Things; bool Valid; };
struct UIBlock { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
struct UIPointer { UIAction* Data; UIBlock* Info; };
static void* g_ui_freed[64]; static int g_ui_freed_count;
static bool g_ui_forget;                                            // second run: the receivers keep nothing, so each action ends inside the row's function
void __cdecl operator delete(void* p) { if (p && g_ui_freed_count < 64) g_ui_freed[g_ui_freed_count++] = p; if (!g_ui_forget) free(p); }   // no address comes back in the second run
static unsigned int g_ui_new[64]; static int g_ui_new_count; static bool g_ui_no_memory;
void* __cdecl operator new(unsigned int size) { if (g_ui_new_count < 64) g_ui_new[g_ui_new_count++] = size; return g_ui_no_memory ? 0 : malloc(size); }
static bool UINewWas(int number, const unsigned int* sizes)         // the memory that the row's function asked for: CAction 16, count block 12, ...
{
    bool right = g_ui_new_count == number;
    for (int i = 0; right && i < number; ++i) right = g_ui_new[i] == sizes[i];
    if (!right) printf("%d calls of operator new, wanted %d of the right sizes\n", g_ui_new_count, number);
    g_ui_new_count = 0;
    return right;
}
static const unsigned int g_ui_sizes[10] = { 16, 12, 16, 12, 16, 12, 16, 12, 16, 12 };
static int UIFreed(void* p) { int n = 0; for (int i = 0; i < g_ui_freed_count; ++i) n += g_ui_freed[i] == p; return n; }
extern "C" void __fastcall DeleteDataOfFable(void* action)          // 0x00429F43
{
    if (action) { ((of_0053fd00::NUISystem::CAction*)action)->~CAction(); operator delete(action); }
}
#pragma comment(linker, "/alternatename:?DeleteData@?$CCountedPointer@VCAction@NUISystem@@@@SIXPAX@Z=@DeleteDataOfFable@4")
static UINode* UIList()
{
    UINode* head = (UINode*)malloc(sizeof(UINode));
    head->Next = head->Prev = head; head->Data = 0;
    return head;
}
static void UIPush(UINode* head, void* data)
{
    UINode* node = (UINode*)malloc(sizeof(UINode));
    node->Data = data; node->Next = head; node->Prev = head->Prev;
    head->Prev->Next = node; head->Prev = node;
}
extern "C" UIAction* __fastcall NewUIAction(UIAction* self)         // CAction::CAction 0x0042BE50
{
    self->ActionType = 0; self->Params = UIList(); self->Things = UIList(); self->Valid = true;
    return self;
}
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@NewUIAction@4")
static UIParam g_ui_params[7]; static int g_ui_order[16], g_ui_count;
static void* __fastcall UIParamDelete(UIParam* self, int, unsigned int flags)
{
    ++self->Deleted;
    if (flags != 1) ++self->FlagsBad;
    if (g_ui_count < 16) g_ui_order[g_ui_count] = (int)(self - g_ui_params);
    ++g_ui_count;
    return self;
}
// The last reference goes: `number` parameters (0..7) of the types SLONG 3, COMPONENT 1, STRING 4, NONE 0, COMPONENT 1, 2, COMPONENT 1.
static bool UIEndIsRight(UIBlock* block, UIAction* action, int number)
{
    static const long types[7] = { 3, 1, 4, 0, 1, 2, 1 };
    static void* vtable[1]; vtable[0] = (void*)&UIParamDelete;
    int i, expected = 0;
    if (!block || block->Data != action || block->RefCount != 1 || !block->DeleteFunc) { printf("the count block is wrong\n"); return false; }
    memset(g_ui_params, 0, sizeof g_ui_params); g_ui_count = 0;
    for (i = 0; i < number; ++i) {
        g_ui_params[i].VTable = vtable; g_ui_params[i].Type = types[i];
        UIPush(action->Params, &g_ui_params[i]);
        UIPush(action->Things, (void*)0x1234);                      // plain numbers: nothing to delete
    }
    g_ui_freed_count = 0;
    block->DeleteFunc(block->Data);
    if (UIFreed(action) != 1) { printf("the action itself was given back %d times\n", UIFreed(action)); return false; }
    for (i = 0; i < 7; ++i) {
        bool deleted = i < number && types[i] != 1;
        if (g_ui_params[i].Deleted != (deleted ? 1 : 0) || g_ui_params[i].FlagsBad) {
            printf("end of an action with %d parameters: number %d, type %ld, was deleted %d times\n", number, i, types[i], g_ui_params[i].Deleted);
            return false;
        }
        if (deleted && g_ui_order[expected++] != i) { printf("the parameters are deleted in another order\n"); return false; }
    }
    return g_ui_count == expected;
}
// What the row hands on: the receiver keeps a reference, as a component does, so that the action outlives the row's function.
struct UICall { void* Self; int Slot; long Type; UIPointer Pointer; };
static UICall g_ui_calls[16]; static int g_ui_call_count;
static UIParam g_ui_ends[16];                                       // one parameter for each action of the second run
static void UIKeep(void* self, int slot, const UIPointer* pointer)
{
    if (g_ui_call_count == 16) { printf("too many actions\n"); exit(2); }
    UICall& call = g_ui_calls[g_ui_call_count++];
    call.Self = self; call.Slot = slot; call.Type = pointer->Data->ActionType; call.Pointer = *pointer;
    if (!g_ui_forget) { ++pointer->Info->RefCount; return; }
    static void* vtable[1]; vtable[0] = (void*)&UIParamDelete;
    for (int i = 0; i < g_ui_call_count - 1; ++i) if (g_ui_calls[i].Pointer.Data == pointer->Data) return;
    UIParam* param = &g_ui_ends[g_ui_call_count - 1];
    param->VTable = vtable; param->Type = 3; param->Deleted = param->FlagsBad = 0;
    UIPush(pointer->Data->Params, param);
}
template <int SLOT> struct UIReceiver { static void __fastcall Add(void* self, int, const UIPointer* pointer) { UIKeep(self, SLOT, pointer); } };
static bool UICallWas(int index, void* self, int slot, long type)
{
    if (index < g_ui_call_count && g_ui_calls[index].Self == self && g_ui_calls[index].Slot == slot && g_ui_calls[index].Type == type) return true;
    printf("action %d: not slot %d with type %ld\n", index, slot, type);
    return false;
}
static int UISame(int index)                                        // how many of the actions from `index` on are this one
{
    int n = 0;
    for (int i = index; i < g_ui_call_count; ++i) n += g_ui_calls[i].Pointer.Data == g_ui_calls[index].Pointer.Data;
    return n;
}
static bool UIEndedInside()                                         // nobody kept an action: it, its count block and its parameter are gone, each once
{
    bool right = true;
    for (int i = 0; right && i < g_ui_call_count; ++i) {
        const UIPointer& p = g_ui_calls[i].Pointer; bool first = true;
        for (int j = 0; j < i; ++j) if (g_ui_calls[j].Pointer.Data == p.Data) first = false;
        right = UIFreed(p.Data) == 1 && UIFreed(p.Info) == 1 && (!first || g_ui_ends[i].Deleted == 1 && !g_ui_ends[i].FlagsBad);
        if (!right) printf("nobody kept action %d: it was given back %d times, its count block %d times, its parameter %d times\n", i, UIFreed(p.Data), UIFreed(p.Info), g_ui_ends[i].Deleted);
    }
    g_ui_call_count = g_ui_freed_count = 0;
    return right;
}
static bool UICallsEndRight(int number)                             // every kept reference is given up; the last one ends the action
{
    if (g_ui_forget) return UIEndedInside();
    for (int i = 0; i < g_ui_call_count; ++i) {
        UIPointer p = g_ui_calls[i].Pointer;
        if (p.Info->RefCount != (unsigned long)UISame(i)) { printf("action %d: %lu references, wanted %d\n", i, p.Info->RefCount, UISame(i)); return false; }
        if (p.Info->RefCount > 1) { --p.Info->RefCount; continue; }
        if (!UIEndIsRight(p.Info, p.Data, number)) return false;
        operator delete(p.Info);
    }
    g_ui_call_count = g_ui_freed_count = 0;
    return true;
}
static void UINotReached() { printf("a function ran that no path of this test reaches\n"); exit(2); }
static void UISlots(void** vtable, int number) { for (int i = 0; i < number; ++i) vtable[i] = (void*)&UINotReached; }
extern "C" UIPointer* __fastcall NewPointerOfRow(UIPointer* self, int, UIAction* action);
#pragma comment(linker, "/alternatename:@NewPointerOfRow@12=??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z")
static bool UIPointerIsRight()                                      // the constructor in the object: an action, none, and no memory for the count block
{
    UIAction action; UIPointer p[2]; bool right = true;
    for (int i = 0; i < 3; ++i) {
        UIAction* data = i == 1 ? 0 : &action;
        p[0].Data = p[1].Data = (UIAction*)0x55; p[0].Info = p[1].Info = (UIBlock*)0x55;
        g_ui_new_count = 0; g_ui_no_memory = i == 2;
        right = NewPointerOfRow(p, 0, data) == p && p[0].Data == data && p[1].Data == (UIAction*)0x55 && p[1].Info == (UIBlock*)0x55 && g_ui_new_count == (i != 1) && right;
        right = (i ? p[0].Info == 0 : p[0].Info && p[0].Info->RefCount == 1 && p[0].Info->Data == data) && right;
        g_ui_no_memory = false;
        if (i == 0) operator delete(p[0].Info);
    }
    g_ui_new_count = g_ui_freed_count = 0;
    if (!right) printf("the constructor of the pointer is wrong\n");
    return right;
}
extern "C" void __fastcall DisplayErrorMessageOfRow(void* self, int, const void* message);
#pragma comment(linker, "/alternatename:@DisplayErrorMessageOfRow@12=?DisplayErrorMessage@CTCHeroOnlineScoreboard@@QAEXABVCWideString@@@Z")
struct UILine { const char* What; const void* Self; const void* Value; };
static UILine g_lines[32]; static int g_line_count;
static void Line(const char* what, const void* self, const void* value) { if (g_line_count < 32) { g_lines[g_line_count].What = what; g_lines[g_line_count].Self = self; g_lines[g_line_count].Value = value; } ++g_line_count; }
static void* g_message_screen[2]; static void* g_first_screen[2]; static void* g_text[2]; static void* g_button[2]; static void* g_mouse[2]; static void* g_manager[1];
extern "C" const char** __fastcall NewCharString(const char** self, int, const char* text, long length) { *self = length == -1 ? text : "?"; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@NewCharString@16")
extern "C" void* __fastcall ManagerOfTest() { return g_manager; }
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@ManagerOfTest@0")
extern "C" void __cdecl AbortOfTest() { printf("abort\n"); exit(2); }
static void __fastcall SetActive(void* self, int, bool active) { Line("active", self, (void*)active); }
static void* __fastcall FindChild(void* self, int, const char* name)
{
    Line("find", self, 0);
    return !strcmp(name, "UI_CONNECTING_TEXT") ? g_text : !strcmp(name, "PC_OK_GAME_OKBUTTON_SCOREBOARD") ? g_button : 0;
}
static void __fastcall SetText(void* self, int, const void* text, bool a, bool b) { Line(a && b ? "text" : "text with false", self, text); }
static void __fastcall AddFocus(void* self, int, void* observer) { Line("add focus", self, observer); }
static void __fastcall Notify(void* self, int, void* observer) { Line("notify", self, observer); }
static void __fastcall ObserveEvent(void* self, int, long event) { Line("event", self, (void*)event); }
static void __fastcall SetFocus(void* self) { Line("focus", self, 0); }
static bool RowIsRight()
{
    static void *slots[160], *first_slots[160], *observer_slots[8], *manager_slots[16];
    UISlots(slots, 160); slots[3] = (void*)&FindChild; slots[48] = (void*)&SetActive; slots[71] = (void*)&UIReceiver<71>::Add; slots[144] = (void*)&SetText;
    UISlots(first_slots, 160); first_slots[48] = (void*)&SetActive;
    UISlots(observer_slots, 8); observer_slots[3] = (void*)&ObserveEvent; observer_slots[6] = (void*)&SetFocus;
    UISlots(manager_slots, 16); manager_slots[5] = (void*)&AddFocus; manager_slots[9] = (void*)&Notify;
    g_first_screen[0] = first_slots; g_message_screen[0] = g_text[0] = g_button[0] = g_mouse[0] = slots; g_button[1] = g_mouse[1] = observer_slots; g_manager[0] = manager_slots;
    unsigned char thing[0x100], inventory[0x300], scoreboard[0x100]; int message = 0;
    for (int number = 0; number <= 7; ++number) {
        memset(thing, 0, sizeof thing); memset(inventory, 0, sizeof inventory); memset(scoreboard, 0, sizeof scoreboard); g_line_count = 0;
        // Every other time component 17 is not in the list: then the function takes what stands behind the last one, as Fable.exe does.
        bool listed = (number & 1) == 0;
        long components[4][2] = { { 0x10, 0 }, { listed ? 0x11 : 0x12, 0 }, { 0x13, 0 }, { 0x14, 0 } };
        components[listed ? 1 : 2][1] = (long)inventory;
        *(void**)(thing + 0x44) = components; *(void**)(thing + 0x48) = components + 2; *(void**)(thing + 0x4c) = components + 3;
        *(unsigned long*)(thing + 0x20) = ~0x20000UL;               // every other component type
        *(void**)(inventory + 0x214) = g_mouse;
        *(void**)(scoreboard + 4) = thing; *(void**)(scoreboard + 0x60) = g_message_screen; *(void**)(scoreboard + 0x64) = g_first_screen;
        DisplayErrorMessageOfRow(scoreboard, 0, &message);
        if (g_line_count || g_ui_call_count) { printf("something happens without an inventory\n"); return false; }
        *(unsigned long*)(thing + 0x20) = 0x20000;                  // component type 17, the inventory
        g_ui_new_count = 0;
        DisplayErrorMessageOfRow(scoreboard, 0, &message);
        const UILine expected[12] = { { "active", g_first_screen, 0 }, { "find", g_message_screen, 0 }, { "text", g_text, &message }, { "find", g_message_screen, 0 },
            { "add focus", g_manager, g_mouse + 1 }, { "add focus", g_manager, g_button + 1 }, { "notify", g_manager, g_mouse + 1 }, { "notify", g_manager, g_button + 1 },
            { "event", g_mouse + 1, (void*)0x19 }, { "focus", g_button + 1, 0 }, { "active", g_message_screen, (void*)1 } };
        if (g_line_count != 11) { printf("%d steps\n", g_line_count); return false; }
        for (int i = 0; i < 11; ++i)
            if (strcmp(g_lines[i].What, expected[i].What) || g_lines[i].Self != expected[i].Self || g_lines[i].Value != expected[i].Value) { printf("step %d is not: %s\n", i, expected[i].What); return false; }
        if (g_ui_call_count != 1 || !UICallWas(0, g_button, 71, 0x112) || !UINewWas(2, g_ui_sizes) || !UICallsEndRight(number)) return false;
    }
    return true;
}
// ---- the model of the function, as before --------------------------------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
// behaviour test: DisplayErrorMessage -- nothing happens without an inventory; otherwise the message screen hides, the
// connecting text gets the message, the OK button gets one action of type 0x112, focus moves pointer -> OK button,
// the pointer re-observes event 0x19 and the scoreboard screen is shown; the counted action is released at the end
struct Action { long Type; };
struct Log { char seq[16][24]; int n; void add(const char* s) { std::strcpy(seq[n++], s); } };
struct Dummy {
    bool HasInventory; bool MessageVisible, ScoreVisible; const char* Text; int Actions; long LastType;
    int Refs; Log log;
    void DisplayErrorMessage(const char* message)
    {
        if (!HasInventory) return;
        MessageVisible = false;
        Text = message;
        Action* a = new Action; Refs = 1;
        a->Type = 0x112;
        ++Actions; LastType = a->Type;
        log.add("focus:pointer"); log.add("focus:ok"); log.add("notify:pointer"); log.add("notify:ok");
        log.add("observe:25"); log.add("ok:slot6");
        ScoreVisible = true;
        if (--Refs == 0) delete a;
    }
};
int main()
{
    if (!UIPointerIsRight() || !RowIsRight() || (g_ui_forget = true, !RowIsRight())) { std::printf("0055ef00_TEST FAIL\n"); return 1; }
    Dummy d; std::memset(&d, 0, sizeof d);
    d.MessageVisible = true;
    d.DisplayErrorMessage("x");
    bool ok = d.MessageVisible && d.Text == 0 && d.Actions == 0 && d.log.n == 0;
    d.HasInventory = true;
    d.DisplayErrorMessage("lost");
    ok = ok && !d.MessageVisible && d.ScoreVisible && std::strcmp(d.Text, "lost") == 0 && d.Actions == 1
         && d.LastType == 0x112 && d.Refs == 0 && d.log.n == 6 && std::strcmp(d.log.seq[4], "observe:25") == 0;
    if (!ok) { std::printf("0055ef00_TEST FAIL\n"); return 1; }
    std::printf("0055ef00_TEST PASS\n");
    return 0;
}