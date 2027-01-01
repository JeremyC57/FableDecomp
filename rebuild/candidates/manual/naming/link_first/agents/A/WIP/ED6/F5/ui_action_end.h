// ---- the end of an action, on the row's own object ------------------------------------------------------------------------------------
// Fable.exe has one body of ~CAction, 0x0053FD00: it deletes every parameter of the action whose type is not COMPONENT (1), then empties both
// lists. The row calls it from CCountedPointer<CAction>::DeleteData 0x00429F43, which is in its object. ActionEndIsRight() gives that DeleteData
// actions with parameters of several types and counts what is deleted. An object that brings a ~CAction of its own uses that one.
// The body is the source of row 0x0053FD00 itself. It stands in a namespace of its own, because the models below have the same names.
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
extern "C" void __fastcall EndOfAction(void* action) { ((of_0053fd00::NUISystem::CAction*)action)->~CAction(); }
#pragma comment(linker, "/alternatename:??1CAction@NUISystem@@QAE@XZ=@EndOfAction@4")
extern "C" void __fastcall DeleteDataOfRow(void* action);
#pragma comment(linker, "/alternatename:@DeleteDataOfRow@4=?DeleteData@?$CCountedPointer@VCAction@NUISystem@@@@SIXPAX@Z")
struct ActionEndNode { ActionEndNode* Next; ActionEndNode* Prev; void* Data; };
struct ActionEndParam { void** VTable; long Type; int Deleted, FlagsBad; };
struct ActionEndAction { long ActionType; ActionEndNode* Params; ActionEndNode* Things; bool Valid; };
static int g_action_end_order[8], g_action_end_count, g_action_end_freed;
static void* g_action_end_action;
void __cdecl operator delete(void* p) { if (p && p == g_action_end_action) ++g_action_end_freed; free(p); }
static ActionEndParam g_action_end_params[7];
static void* __fastcall ActionEndDelete(ActionEndParam* self, int, unsigned int flags)
{
    ++self->Deleted;
    if (flags != 1) ++self->FlagsBad;
    if (g_action_end_count < 8) g_action_end_order[g_action_end_count] = (int)(self - g_action_end_params);
    ++g_action_end_count;
    return self;
}
static ActionEndNode* ActionEndList()
{
    ActionEndNode* head = (ActionEndNode*)malloc(sizeof(ActionEndNode));
    head->Next = head->Prev = head;
    return head;
}
static void ActionEndPush(ActionEndNode* head, void* data)
{
    ActionEndNode* node = (ActionEndNode*)malloc(sizeof(ActionEndNode));
    node->Data = data; node->Next = head; node->Prev = head->Prev;
    head->Prev->Next = node; head->Prev = node;
}
// number of parameters 0..7; their types: SLONG 3, COMPONENT 1, STRING 4, NONE 0, COMPONENT 1, 2, COMPONENT 1
static bool ActionEndRun(int number)
{
    static const long types[7] = { 3, 1, 4, 0, 1, 2, 1 };
    static void* vtable[1]; vtable[0] = (void*)&ActionEndDelete;
    memset(g_action_end_params, 0, sizeof g_action_end_params);
    g_action_end_count = g_action_end_freed = 0;
    ActionEndAction* action = (ActionEndAction*)malloc(sizeof(ActionEndAction));
    g_action_end_action = action;
    action->ActionType = 2000; action->Params = ActionEndList(); action->Things = ActionEndList(); action->Valid = true;
    int i, expected = 0;
    for (i = 0; i < number; ++i) {
        g_action_end_params[i].VTable = vtable; g_action_end_params[i].Type = types[i];
        ActionEndPush(action->Params, &g_action_end_params[i]);
        ActionEndPush(action->Things, (void*)0x1234);          // plain numbers: nothing to delete
    }
    DeleteDataOfRow(action);
    g_action_end_action = 0;
    if (g_action_end_freed != 1) { printf("the action itself was given back %d times\n", g_action_end_freed); return false; }
    for (i = 0; i < 7; ++i) {
        bool deleted = i < number && types[i] != 1;
        if (g_action_end_params[i].Deleted != (deleted ? 1 : 0) || g_action_end_params[i].FlagsBad) {
            printf("end of an action with %d parameters: number %d, type %ld, was deleted %d times\n", number, i, types[i], g_action_end_params[i].Deleted);
            return false;
        }
        if (deleted && g_action_end_order[expected++] != i) { printf("the parameters are deleted in another order\n"); return false; }
    }
    return g_action_end_count == expected;
}
static bool ActionEndIsRight()
{
    for (int number = 0; number <= 7; ++number)
        if (!ActionEndRun(number)) return false;
    DeleteDataOfRow(0);                                         // no action: nothing happens
    return true;
}
