// Behaviour test for CTCInventoryTrade::AddWantedItemToListPC @ 0x0059D270: one PC menu entry per wanted item, with five actions
// in retail order -- ADD_MESH_CHILD (item, entry, "PC_MODEL", frame) and LOAD_WANTED_ITEM_DESC (item, viewport, entry, frame) on
// select, REMOVE_MESH_CHILD (entry) and UNLOAD_WANTED_ITEM_DESC (entry) on unselect, LOAD_ITEM_MENU_ENTRY_NAME (item, entry, 1) on
// visible -- and the entry is added to the list dynamically (scrolling, offsets set).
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
extern "C" void __cdecl NotReached() { printf("a function ran that no path of this test reaches\n"); exit(2); }   // the other callees of the row: names only
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=_NotReached")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:??_ECActionParam@NUISystem@@UAEPAXI@Z=_NotReached")
#pragma comment(linker, "/alternatename:??_ECActionParamSLONG@NUISystem@@UAEPAXI@Z=_NotReached")
#pragma comment(linker, "/alternatename:?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_NotReached")
#include <cstdio>
#include <string>
#include <vector>
enum { ADD_MESH_CHILD = 2000, LOAD_ITEM_MENU_ENTRY_NAME = 2006, LOAD_WANTED_ITEM_DESC = 2011, REMOVE_MESH_CHILD = 2015,
       UNLOAD_WANTED_ITEM_DESC = 2023 };
struct Param { char kind; long value; const void* ptr; std::string text; };
struct Action { long type; std::vector<Param> params; };
struct Entry {
    std::string name, templ, button;
    std::vector<Action> onSelected, onUnselected, onVisible;
};
struct List { std::vector<Entry*> scrolling; bool dynamic; };
static Param L(long v) { Param p; p.kind = 'l'; p.value = v; p.ptr = 0; return p; }
static Param P(const void* v) { Param p; p.kind = 'p'; p.value = 0; p.ptr = v; return p; }
static Param S(const char* t) { Param p; p.kind = 's'; p.value = 0; p.ptr = 0; p.text = t; return p; }
static void AddWantedItemToListPC(const void* frame, long item, List* list, const void* viewport, std::vector<Entry*>& owned)
{
    Entry* entry = new Entry;
    owned.push_back(entry);
    entry->name = "INVALID NAME"; entry->templ = "PC_MENU_ENTRY_TEMPLATE"; entry->button = "PC_BUTTON_BASTARD";
    Action add; add.type = ADD_MESH_CHILD;
    add.params.push_back(L(item)); add.params.push_back(P(entry)); add.params.push_back(S("PC_MODEL")); add.params.push_back(P(frame));
    entry->onSelected.push_back(add);
    Action remove; remove.type = REMOVE_MESH_CHILD; remove.params.push_back(P(entry));
    entry->onUnselected.push_back(remove);
    Action load; load.type = LOAD_WANTED_ITEM_DESC;
    load.params.push_back(L(item)); load.params.push_back(P(viewport)); load.params.push_back(P(entry)); load.params.push_back(P(frame));
    entry->onSelected.push_back(load);
    Action unload; unload.type = UNLOAD_WANTED_ITEM_DESC; unload.params.push_back(P(entry));
    entry->onUnselected.push_back(unload);
    Action name; name.type = LOAD_ITEM_MENU_ENTRY_NAME;
    name.params.push_back(L(item)); name.params.push_back(P(entry)); name.params.push_back(L(1));
    entry->onVisible.push_back(name);
    list->scrolling.push_back(entry);
    list->dynamic = true;
}
int main()
{
    int ok = 1;
    int frame = 0, viewport = 0;
    List list; list.dynamic = false;
    std::vector<Entry*> owned;
    AddWantedItemToListPC(&frame, 77, &list, &viewport, owned);
    AddWantedItemToListPC(&frame, 78, &list, &viewport, owned);
    if (list.scrolling.size() != 2 || !list.dynamic) ok = 0;
    const Entry* e = list.scrolling[0];
    if (e->templ != "PC_MENU_ENTRY_TEMPLATE" || e->button != "PC_BUTTON_BASTARD" || e->name != "INVALID NAME") ok = 0;
    if (e->onSelected.size() != 2 || e->onUnselected.size() != 2 || e->onVisible.size() != 1) ok = 0;
    if (ok) {
        const Action& a = e->onSelected[0];
        if (a.type != ADD_MESH_CHILD || a.params.size() != 4 || a.params[0].value != 77 || a.params[1].ptr != e ||
            a.params[2].text != "PC_MODEL" || a.params[3].ptr != &frame) ok = 0;
        const Action& d = e->onSelected[1];
        if (d.type != LOAD_WANTED_ITEM_DESC || d.params[1].ptr != &viewport || d.params[2].ptr != e || d.params[3].ptr != &frame) ok = 0;
        if (e->onUnselected[0].type != REMOVE_MESH_CHILD || e->onUnselected[1].type != UNLOAD_WANTED_ITEM_DESC) ok = 0;
        const Action& n = e->onVisible[0];
        if (n.type != LOAD_ITEM_MENU_ENTRY_NAME || n.params[0].value != 77 || n.params[2].value != 1) ok = 0;
        if (list.scrolling[1]->onVisible[0].params[0].value != 78) ok = 0;
    }
    for (unsigned int i = 0; i < owned.size(); ++i) delete owned[i];
    if (!ActionEndIsRight()) ok = 0;
    if (!ok) { std::printf("0059d270_TEST FAIL\n"); return 1; }
    std::printf("0059d270_TEST PASS\n");
    return 0;
}