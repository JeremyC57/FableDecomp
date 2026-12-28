// Behaviour test for 0x0056A980 CTCBoastUI::BoastTaken(const CQuestManager::CBoast*), linked with the row object: the entry of the boast leaves BoastGroups (+0x0C);
// every menu left whose group bits meet those of the boast is refreshed and selects its first child of type 8; the boasting crowd of the parent thing (interface
// 0x73) hears of the boast; when the quest manager has no boast left, the crowd is told and the menu closes; last the hero plays "ST_BOAST".
// Every function that the row calls is a stub which writes one letter; the letters of a run are compared with what is to be expected.
#include <stdio.h>
#include <string.h>

typedef unsigned char byte;
static char g_log[128]; static int g_n = 0, g_wrong = 0;
static void Log(char c) { if (g_n < 127) { g_log[g_n++] = c; g_log[g_n] = 0; } }
static void Check(bool ok) { if (!ok) ++g_wrong; }

// the names of the row; their objects are plain memory below
class CCharString { public: void* Data; CCharString(const char* text, long length); ~CCharString(); };
class CWideString { public: void* Data; ~CWideString(); };
class CQuestManager { public: class CBoast; };
class CThingCreatureBase; class CPlayerGui { public: void Open(); };
class CSoundPair { public: long First, Second; };
class CCreatureActionBase { public: virtual void v00(); byte Body[0xA4]; virtual ~CCreatureActionBase(); };
class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    byte Anim[0x0C];
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation, float blend, const CSoundPair& sound, bool a, bool b, bool c, long d, long e); };
class CThingCreatureBase { public: bool SetCurrentAction(const CCreatureActionBase& action); };
class CTCBoastingCrowdControl { public: void OnHeroBoast(const CQuestManager::CBoast* boast); void OnNoBoastsRemain(); };
class CGameCameraManager { public: void SetAutomaticCameraControl(); };
class CMainGameComponent { protected: static CMainGameComponent* PMainGameComponent; public: static void Set(void* p) { PMainGameComponent = (CMainGameComponent*)p; } };
template <class T> class CCountedPointer { public: T* Data; void* Info; };
template <class T> class CTBaseSingletonNoDefaultAlloc { static CCountedPointer<T> PClass; public: static void Set(void* p) { PClass.Data = (T*)p; } };
template <class T> CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass = { 0, 0 };
CMainGameComponent* CMainGameComponent::PMainGameComponent = 0;
class CTCBoastUI { public: void BoastTaken(const CQuestManager::CBoast* boast); };

// memory of a run
struct CNode { byte color; CNode* parent; CNode* left; CNode* right; void* menu; long id, cost, reward; void* script; void* text; void* title; byte evil, failed, completed; long group; };
struct CChild { void* component; long data; };
struct CMenu { void** table; int refreshed, selected, select_calls; CChild* start; CChild* finish; CChild* end; };
struct CComponent { void** table; long type; };
static byte g_ui[0x2C], g_thing[0x50], g_quest[0x70], g_game[0x28], g_world[0x38], g_boast[0x20], g_crowd, g_camera, g_gui;
static CNode g_header, g_node[3];
static CMenu g_menu[3]; static CComponent g_part[3][3]; static CChild g_child[3][3];
static void* g_menuTable[94]; static void* g_partTable[66];
static struct { void* next; void* prev; } g_list, g_listItem;
static struct { long type; void* component; } g_tc[3];
static CNode* g_out = 0;

static void __fastcall Trap() { ++g_wrong; }
static void* __fastcall GetChildren(CMenu* menu, int) { return &menu->start; }
static void __fastcall SetSelection(CMenu* menu, int, unsigned long i) { ++menu->select_calls; menu->selected = (int)i; Log('s'); }
static void __fastcall Refresh(CMenu* menu, int) { ++menu->refreshed; Log('r'); }
static long __fastcall GetType(CComponent* part, int) { return part->type; }

namespace std { struct _Rb_tree_node_base; template <class D> class _Rb_global { public:
    static _Rb_tree_node_base* __cdecl _Rebalance_for_erase(_Rb_tree_node_base*, _Rb_tree_node_base*&, _Rb_tree_node_base*&, _Rb_tree_node_base*&); };
template <> _Rb_tree_node_base* __cdecl _Rb_global<bool>::_Rebalance_for_erase(_Rb_tree_node_base* node, _Rb_tree_node_base*& root, _Rb_tree_node_base*& leftmost, _Rb_tree_node_base*& rightmost)
{                                                               // the nodes hang in a chain to the right
    Log('E'); g_out = (CNode*)node;
    Check((void*)&root == &g_header.parent && (void*)&leftmost == &g_header.left && (void*)&rightmost == &g_header.right);
    CNode* n = g_out;
    if (n->parent == &g_header) g_header.parent = n->right; else n->parent->right = n->right;
    if (n->right) n->right->parent = n->parent;
    if (g_header.left == n) g_header.left = n->right ? n->right : &g_header;
    if (g_header.right == n) g_header.right = n->parent;
    return node;
} }
extern "C" void __cdecl free(void* block) { if (block >= (void*)g_node && block < (void*)(g_node + 3)) { Log('F'); Check(block == g_out); } }
CWideString::~CWideString() { if (g_out && (void*)this == &g_out->title) Log('T'); else if (g_out && (void*)this == &g_out->text) Log('X'); else ++g_wrong; }
CCharString::CCharString(const char* text, long length) { Data = (void*)0x5757; Log('A'); Check(strcmp(text, "ST_BOAST") == 0 && length == -1); }
CCharString::~CCharString() { if (g_out && (void*)this == &g_out->script) Log('S'); else { Log('z'); Check(Data == (void*)0x5757); } }
void CTCBoastingCrowdControl::OnHeroBoast(const CQuestManager::CBoast* boast) { Log('h'); Check((void*)this == &g_crowd && (const void*)boast == g_boast); }
void CTCBoastingCrowdControl::OnNoBoastsRemain() { Log('n'); Check((void*)this == &g_crowd); }
void CGameCameraManager::SetAutomaticCameraControl() { Log('c'); Check((void*)this == &g_camera); }
void CPlayerGui::Open() { Log('o'); Check((void*)this == &g_gui); }
void CCreatureActionBase::v00() { }
CCreatureActionBase::~CCreatureActionBase() { Log('a'); }
CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation, float blend, const CSoundPair& sound, bool a, bool b, bool c, long d, long e)
{
    Log('P'); Check((void*)&creature == g_thing && animation.Data == (void*)0x5757 && blend == 0.0f && sound.First == 0 && sound.Second == 0 && !a && b && !c && d == 0 && e == 0);
}
bool CThingCreatureBase::SetCurrentAction(const CCreatureActionBase&) { Log('C'); Check((void*)this == g_thing); return true; }

static void Build()
{
    static const long type[3][3] = { { 8, 8, 8 }, { 3, 8, 8 }, { 1, 2, 3 } };
    int i, j;
    for (i = 0; i < 94; ++i) g_menuTable[i] = (void*)Trap;
    for (i = 0; i < 66; ++i) g_partTable[i] = (void*)Trap;
    g_menuTable[0xD4 / 4] = (void*)GetChildren; g_menuTable[0x100 / 4] = (void*)SetSelection; g_menuTable[0x174 / 4] = (void*)Refresh; g_partTable[0x104 / 4] = (void*)GetType;
    memset(g_ui, 0, sizeof(g_ui)); memset(g_thing, 0, sizeof(g_thing)); memset(g_boast, 0, sizeof(g_boast));
    for (i = 0; i < 3; ++i) {
        CMenu* m = &g_menu[i]; CNode* n = &g_node[i];
        m->table = g_menuTable; m->refreshed = m->select_calls = 0; m->selected = -1; m->start = g_child[i]; m->finish = m->end = g_child[i] + 3;
        for (j = 0; j < 3; ++j) { g_part[i][j].table = g_partTable; g_part[i][j].type = type[i][j]; g_child[i][j].component = &g_part[i][j]; }
        n->color = 1; n->left = 0; n->right = i < 2 ? &g_node[i + 1] : 0; n->parent = i ? &g_node[i - 1] : &g_header; n->menu = m; n->id = 10 + i; n->group = i == 2 ? 6 : i + 1;
    }
    g_header.color = 0; g_header.parent = g_header.left = &g_node[0]; g_header.right = &g_node[2];
    *(void**)(g_ui + 0x04) = g_thing; *(void**)(g_ui + 0x0C) = &g_header; *(long*)(g_ui + 0x10) = 3;
    g_tc[0].type = 0x20; g_tc[1].type = 0x73; g_tc[1].component = &g_crowd; g_tc[2].type = 0x90;
    *(void**)(g_thing + 0x44) = g_tc; *(void**)(g_thing + 0x48) = g_tc + 3;
    *(void**)(g_quest + 0x68) = &g_list; *(void**)(g_game + 0x24) = g_world; *(void**)(g_world + 0x34) = &g_camera;
    CTBaseSingletonNoDefaultAlloc<CQuestManager>::Set(g_quest); CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Set(&g_gui); CMainGameComponent::Set(g_game);
}
static bool Run(long id, long group, bool crowd, bool left, bool active, bool requested, const char* want, int count, int quitting, int still)
{
    Build();
    *(long*)g_boast = id; *(long*)(g_boast + 0x1C) = group;
    *(unsigned long*)(g_thing + 0x20 + (0x73 >> 5) * 4) = crowd ? 1UL << (0x73 & 31) : ~(1UL << (0x73 & 31));
    g_list.next = g_list.prev = left ? (void*)&g_listItem : (void*)&g_list;
    g_ui[0x18] = active; g_ui[0x2A] = requested;
    g_n = g_wrong = 0; g_log[0] = 0; g_out = 0;
    ((CTCBoastUI*)g_ui)->BoastTaken((const CQuestManager::CBoast*)g_boast);
    return strcmp(g_log, want) == 0 && g_wrong == 0 && *(long*)(g_ui + 0x10) == count && g_ui[0x28] == quitting && g_ui[0x2A] == still;
}

int main()
{
    int bad = 0;
    // boast 10 of group 1 goes; no other menu has bit 1; two boasts are left over
    if (!Run(10, 1, true, true, true, true, "ETXSFhAPCaz", 2, 0, 1) || g_out != &g_node[0]) bad |= 1;
    // boast 11 of group 2 goes; menu 2 (bits 2 and 4) is refreshed, it has no child of type 8
    if (!Run(11, 2, false, true, true, true, "ETXSFrAPCaz", 2, 0, 1) || g_out != &g_node[1] || g_menu[2].refreshed != 1 || g_menu[2].select_calls) bad |= 2;
    // an unknown boast of groups 1 and 2: nothing goes, all three menus are refreshed, the first child of type 8 is selected
    if (!Run(99, 3, true, true, true, true, "rsrsrhAPCaz", 3, 0, 1) || g_out || g_menu[0].selected != 0 || g_menu[1].selected != 1 || g_menu[2].selected != -1) bad |= 4;
    // no boast left: the crowd is told, the open menu closes
    if (!Run(12, 6, true, false, true, true, "ETXSFrshncoAPCaz", 2, 1, 1) || g_out != &g_node[2]) bad |= 8;
    // the same with a menu that was only asked for, and with one that was not
    if (!Run(12, 8, false, false, false, true, "ETXSFAPCaz", 2, 0, 0)) bad |= 16;
    if (!Run(12, 8, true, false, true, false, "ETXSFhnAPCaz", 2, 0, 0)) bad |= 32;
    if (bad) { printf("0056a980_TEST FAIL %d %s\n", bad, g_log); return 1; }
    printf("0056a980_TEST PASS\n");
    return 0;
}
