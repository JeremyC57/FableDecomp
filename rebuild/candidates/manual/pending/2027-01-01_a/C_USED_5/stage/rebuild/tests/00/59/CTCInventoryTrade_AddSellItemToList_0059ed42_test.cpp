// Behaviour test for 0x0059ED42 CTCInventoryTrade::AddSellItemToList: the branch/plain template choice, the ItemsToSell
// record, the seven actions (types, long parameters, extra params) and the list insertion side.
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
#pragma comment(linker, "/alternatename:?GetBuildingThing@CTCInventoryBase@NInventory@@QBEPAVCThing@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsValidStockItem@CTCShop@@QBE_NJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@2@0@Z=_NotReached")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=_NotReached")
#include <cstdio>
#include <cstring>

struct Component {
    const char* definition;
    int cleared;
    int selected[4]; int nSelected;     // action types added through AddSelectedAction
    int secondary;                      // AddSecondaryAction type
    int focus[4]; int nFocus;
    int unfocus;
    Component* userParam;
};
struct Action {
    long type;
    long longs[4]; int nLongs;
    void* params[4]; int nParams;
    int strings;
};
static Component g_components[4];
static int g_nComponents;
static Action g_actions[16];
static int g_nActions;
static Component* CreateMenuEntry(const char* definition)
{
    Component* c = &g_components[g_nComponents++];
    std::memset(c, 0, sizeof(*c));
    c->definition = definition;
    return c;
}
static Action* NewAction() { Action* a = &g_actions[g_nActions++]; std::memset(a, 0, sizeof(*a)); return a; }
struct SellRecord { Component* entry; long defIndex; long count; };
struct Trade {
    bool shopHasDefault;
    SellRecord records[4]; int nRecords;
    Component* top[4]; int nTop;
    Component* bottom[4]; int nBottom;
    bool AddSellItemToList(long defIndex, long count, void* viewport, bool addToTop)
    {
        bool isBranch = true;
        Component* entry;
        if (shopHasDefault) {
            entry = CreateMenuEntry("UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW");
        } else {
            isBranch = false;
            entry = CreateMenuEntry("UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW");
            entry->cleared = 1;
        }
        SellRecord r = { entry, defIndex, count };
        records[nRecords++] = r;
        Action* select = NewAction(); select->type = 0x7d0; select->longs[select->nLongs++] = defIndex;
        select->params[select->nParams++] = entry; select->strings = 1; entry->selected[entry->nSelected++] = 0x7d0;
        Action* focus = NewAction(); focus->type = 0x7df; focus->params[focus->nParams++] = entry; entry->focus[entry->nFocus++] = 0x7df;
        Action* view = NewAction(); view->type = 0x7d7; view->longs[view->nLongs++] = defIndex;
        view->params[view->nParams++] = viewport; view->params[view->nParams++] = entry; entry->selected[entry->nSelected++] = 0x7d7;
        Action* focusView = NewAction(); focusView->type = 0x7e3; focusView->params[focusView->nParams++] = entry; entry->focus[entry->nFocus++] = 0x7e3;
        Action* sell = NewAction(); sell->type = 0x7d8; sell->longs[sell->nLongs++] = defIndex; sell->params[sell->nParams++] = entry;
        entry->secondary = 0x7d8;
        Action* focusSell = NewAction(); focusSell->type = 0x7e4; focusSell->params[focusSell->nParams++] = entry; entry->focus[entry->nFocus++] = 0x7e4;
        Action* unfocus = NewAction(); unfocus->type = 0x7d6; unfocus->longs[unfocus->nLongs++] = defIndex;
        unfocus->params[unfocus->nParams++] = entry; unfocus->longs[unfocus->nLongs++] = count; entry->unfocus = 0x7d6;
        entry->userParam = entry;
        if (addToTop) top[nTop++] = entry; else bottom[nBottom++] = entry;
        return isBranch;
    }
};

int main()
{
    Trade t; std::memset(&t, 0, sizeof(t));
    int viewport;
    t.shopHasDefault = true;
    bool a = t.AddSellItemToList(42, 3, &viewport, false);
    t.shopHasDefault = false;
    bool b = t.AddSellItemToList(7, 1, &viewport, true);
    bool ok = a && !b && t.nRecords == 2 && t.records[0].defIndex == 42 && t.records[0].count == 3
        && t.records[1].entry == &g_components[1] && std::strcmp(g_components[0].definition, "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW") == 0
        && std::strcmp(g_components[1].definition, "UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW") == 0 && g_components[1].cleared && !g_components[0].cleared
        && g_nActions == 14 && g_actions[2].type == 0x7d7 && g_actions[2].params[0] == &viewport && g_actions[6].longs[1] == 3
        && g_components[0].nSelected == 2 && g_components[0].nFocus == 3 && g_components[0].secondary == 0x7d8
        && t.nBottom == 1 && t.bottom[0] == &g_components[0] && t.nTop == 1 && t.top[0] == &g_components[1];
    if (!ActionEndIsRight()) ok = 0;
    if (!ok) { std::printf("0059ed42_TEST FAIL\n"); return 1; }
    std::printf("0059ed42_TEST PASS\n");
    return 0;
}