// Behaviour test for 0x00540620 NUISystem::CEditBox::Initialise()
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
extern "C" void __fastcall InitialiseOfRow(void* self);
#pragma comment(linker, "/alternatename:@InitialiseOfRow@4=?Initialise@CEditBox@NUISystem@@UAEXXZ")
static unsigned char g_def[0x200], g_box[0x200], g_parent[0x200]; static int g_def_gone, g_base; static void* g_parent_now;
static void __fastcall DefGone(void*) { ++g_def_gone; }
static void** __fastcall GetDefOfBox(void*, int, void** result) { ++*(long*)(g_def + 4); *result = g_def; return result; }
static void* __fastcall ParentOfBox(void*) { return g_parent_now; }
extern "C" void __fastcall BaseInitialise(void* self) { if (self == g_box) ++g_base; }
#pragma comment(linker, "/alternatename:?Initialise@CChangingStateComponent@NUISystem@@UAEXXZ=@BaseInitialise@4")
static bool RowIsRight()
{
    static void *def_slots[2], *slots[160], *parent_slots[160], *never[1];
    UISlots(def_slots, 2); def_slots[1] = (void*)&DefGone;
    UISlots(slots, 160); slots[108] = (void*)&GetDefOfBox; slots[52] = (void*)&ParentOfBox; slots[148] = (void*)&UIReceiver<148>::Add;
    UISlots(parent_slots, 160); parent_slots[71] = (void*)&UIReceiver<71>::Add;
    UISlots(never, 1);
    for (int run = 0; run < 32; ++run) {
        bool button = (run & 1) != 0, parent = (run & 2) != 0; int owners = run >> 2 & 1;   // without another owner the def goes at the end
        memset(g_def, 0, sizeof g_def); memset(g_box, 0, sizeof g_box); memset(g_parent, 0, sizeof g_parent); g_def_gone = g_base = 0;
        *(void***)g_def = def_slots; *(void***)g_box = slots; *(void***)g_parent = parent_slots; g_parent_now = parent ? g_parent : 0;
        *(void***)(g_box + 0x18) = never; *(long*)(g_box + 0x1c) = 1;   // the box as a parameter: type COMPONENT, never deleted
        g_def[0x1cc] = button; *(long*)(g_def + 4) = owners;
        g_ui_new_count = 0;
        InitialiseOfRow(g_box);
        if (g_base != 1 || g_def_gone != !owners || *(long*)(g_def + 4) != owners) { printf("run %d: base %d, def gone %d, owners %ld\n", run, g_base, g_def_gone, *(long*)(g_def + 4)); return false; }
        if (!button || !parent) { if (g_ui_call_count) { printf("run %d: actions without a button parent\n", run); return false; } continue; }
        if (g_ui_call_count != 3 || !UICallWas(0, g_box, 148, 0xBCB) || !UICallWas(1, g_parent, 71, 0xBCB) || !UICallWas(2, g_parent, 71, 0xBCA)) return false;
        if (g_ui_calls[0].Pointer.Data != g_ui_calls[1].Pointer.Data || g_ui_calls[0].Pointer.Info != g_ui_calls[1].Pointer.Info) return false;
        UINode* list = g_ui_calls[2].Pointer.Data->Params;
        if (!g_ui_forget && (list->Next == list || list->Next->Data != g_box + 0x18 || list->Next->Next != list || list->Prev != list->Next || list->Next->Prev != list)) { printf("the box is not the parameter\n"); return false; }
        if (!UINewWas(4, g_ui_sizes) || !UICallsEndRight(run / 4)) return false;
    }
    return true;
}
// ---- the model of the function, as before --------------------------------------------------------------------------------------------------
#include <cstdio>

struct CActionParam { int Tag; };
struct CAction { long ActionType; CActionParam* Params[4]; int ParamCount; CAction() : ActionType(0), ParamCount(0) { } };
struct CComponent {
    CAction* LeftClicked[4]; int LeftClickedCount;
    CComponent() : LeftClickedCount(0) { }
    void AddActionOnLeftClicked(CAction* a) { LeftClicked[LeftClickedCount++] = a; }
};
static int g_baseInits = 0;
struct CEditBox : CComponent {
    CActionParam ParamBase;
    bool ParentIsButton;
    CComponent* Parent;
    CAction* OnEnter[4]; int OnEnterCount;
    CEditBox() : ParentIsButton(false), Parent(0), OnEnterCount(0) { }
    void AddActionOnEnter(CAction* a) { OnEnter[OnEnterCount++] = a; }
    void Initialise()
    {
        ++g_baseInits;
        if (ParentIsButton && Parent) {
            CAction* enterAction = new CAction; enterAction->ActionType = 0xBCB;
            AddActionOnEnter(enterAction);
            CAction* clickAction = new CAction; clickAction->ActionType = 0xBCA;
            clickAction->Params[clickAction->ParamCount++] = &ParamBase;
            Parent->AddActionOnLeftClicked(enterAction);
            Parent->AddActionOnLeftClicked(clickAction);
        }
    }
};

int main()
{
    if (!UIPointerIsRight() || !RowIsRight() || (g_ui_forget = true, !RowIsRight())) { std::printf("00540620_TEST FAIL\n"); return 1; }
    CComponent parent;
    CEditBox plain; plain.Initialise();
    if (g_baseInits != 1 || plain.OnEnterCount != 0) { std::printf("00540620_TEST FAIL\n"); return 1; }
    CEditBox orphan; orphan.ParentIsButton = true; orphan.Initialise();           // no parent: nothing wired
    if (orphan.OnEnterCount != 0) { std::printf("00540620_TEST FAIL\n"); return 1; }
    CEditBox box; box.ParentIsButton = true; box.Parent = &parent; box.Initialise();
    if (box.OnEnterCount != 1 || box.OnEnter[0]->ActionType != 0xBCB) { std::printf("00540620_TEST FAIL\n"); return 1; }
    if (parent.LeftClickedCount != 2 || parent.LeftClicked[0] != box.OnEnter[0] || parent.LeftClicked[1]->ActionType != 0xBCA) { std::printf("00540620_TEST FAIL\n"); return 1; }
    if (parent.LeftClicked[1]->ParamCount != 1 || parent.LeftClicked[1]->Params[0] != &box.ParamBase) { std::printf("00540620_TEST FAIL\n"); return 1; }
    delete parent.LeftClicked[0]; delete parent.LeftClicked[1];
    std::printf("00540620_TEST PASS\n");
    return 0;
}