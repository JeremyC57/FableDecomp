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
extern "C" void __fastcall ResetOfRow(UIPointer* self, int, UIAction* action);
#pragma comment(linker, "/alternatename:@ResetOfRow@12=?Reset@?$CCountedPointer@VCAction@NUISystem@@@@QAEXPAVCAction@NUISystem@@@Z")
extern "C" void __fastcall ReleaseDataOfFable(UIPointer* self)      // 0x00429160
{
    UIBlock* block = self->Info;
    if (block && --block->RefCount == 0) { block->DeleteFunc(block->Data); operator delete(block); }
    self->Data = 0; self->Info = 0;
}
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCAction@NUISystem@@@@QAEXXZ=@ReleaseDataOfFable@4")
static bool RowIsRight()
{
    for (int number = 0; number <= 7; ++number) {
        UIPointer p = { 0, 0 };
        UIAction* first = NewUIAction((UIAction*)malloc(sizeof(UIAction)));
        UIAction* second = NewUIAction((UIAction*)malloc(sizeof(UIAction)));
        g_ui_new_count = 0;
        ResetOfRow(&p, 0, first);
        if (!UINewWas(1, g_ui_sizes + 1) || p.Data != first || !p.Info || p.Info->RefCount != 1 || p.Info->Data != first) return false;
        g_ui_freed_count = 0;
        ResetOfRow(&p, 0, second);                                  // the first action ends here
        if (UIFreed(first) != 1 || UIFreed(second) || p.Data != second || !UIEndIsRight(p.Info, second, number)) return false;
        operator delete(p.Info); p.Data = 0; p.Info = 0;
    }
    UIPointer none = { 0, 0 };
    ResetOfRow(&none, 0, 0);
    return none.Data == 0 && none.Info == 0;
}
// ---- the model of the function, as before --------------------------------------------------------------------------------------------------
// The model has names of the real classes; they get names of their own, or the linker would mix the two.
#define NUISystem ModelOfNUISystem
#define CCountedPointer ModelOfCCountedPointer
#define CCPPointerInfo ModelOfCCPPointerInfo
#include <cstdio>
#ifndef _MSC_VER
#define __fastcall
#endif
// CCountedPointer::Reset(T* object) -- release the old share then adopt a new raw object
// Grade: pending owner naming preflight; historical exact grade2 preserved
// Leaf: ?Reset@?$CCountedPointer@VCAction@NUISystem@@@@QAEXPAVCAction@NUISystem@@@Z
// Flags:
// Retail: 005791e5, 59 bytes. PDB Reset/DeleteData, destructor-feed and callback targets prove NUISystem::CAction.
// PDB complete member layout Data@0,Info@4 and no base fields; CCPPointerInfo ctor exact KP6IXPAX@Z0.
#pragma optimize("s", on)
namespace NUISystem { class CAction; }
class CCPPointerInfo { public:
 unsigned long RefCount;
 void (__fastcall* DeleteFunc)(void*);
 void* Data;
 CCPPointerInfo(unsigned long n, void (__fastcall* fn)(void*), void* p)
 : RefCount(n), DeleteFunc(fn), Data(p) {}
};
template<class T> class CCountedPointer { public:
 T* Data;
 CCPPointerInfo* Info;
 ~CCountedPointer();
 static void __fastcall DeleteData(void*);
 void Reset(T* object);
};
template<class T> void CCountedPointer<T>::Reset(T* object)
{
 this->~CCountedPointer<T>();
 Data=object;
 if (Data) Info=new CCPPointerInfo(1, DeleteData, Data);
}
template void CCountedPointer<NUISystem::CAction>::Reset(NUISystem::CAction*);

// Fixture-only empty pointee type: source uses it solely through pointer identity.
namespace NUISystem{class CAction{};}
static void*deletedObject=0;static unsigned int deletedCount=0;
template<class T>void __fastcall CCountedPointer<T>::DeleteData(void*p){deletedObject=p;++deletedCount;}
template<class T>CCountedPointer<T>::~CCountedPointer(){
 if(Info&&--Info->RefCount==0){Info->DeleteFunc(Info->Data);delete Info;}
 Data=0;Info=0;
}
typedef char InfoLayout[sizeof(CCPPointerInfo)==12?1:-1];
int main(){
    if (!RowIsRight() || (g_ui_forget = true, !RowIsRight())) { std::printf("005791e5_TEST FAIL\n"); return 1; }
 NUISystem::CAction oldObject,newObject;CCountedPointer<NUISystem::CAction>value;
 CCPPointerInfo*shared=new CCPPointerInfo(2,CCountedPointer<NUISystem::CAction>::DeleteData,&oldObject);
 value.Data=&oldObject;value.Info=shared;value.Reset(&newObject);
 if(shared->RefCount!=1||deletedCount||value.Data!=&newObject||!value.Info||value.Info->RefCount!=1||value.Info->Data!=&newObject||value.Info->DeleteFunc!=CCountedPointer<NUISystem::CAction>::DeleteData)return 1;
 delete shared;value.Reset(0);if(value.Data||value.Info||deletedCount!=1||deletedObject!=&newObject)return 2;
 value.Reset(0);if(value.Data||value.Info||deletedCount!=1)return 3;
 value.Data=&oldObject;value.Info=new CCPPointerInfo(1,CCountedPointer<NUISystem::CAction>::DeleteData,&oldObject);value.Reset(&newObject);
 if(deletedCount!=2||deletedObject!=&oldObject||value.Info->RefCount!=1)return 4;
 value.Reset(0);if(deletedCount!=3||deletedObject!=&newObject)return 5;
 std::puts("005791e5_TEST PASS");return 0;}