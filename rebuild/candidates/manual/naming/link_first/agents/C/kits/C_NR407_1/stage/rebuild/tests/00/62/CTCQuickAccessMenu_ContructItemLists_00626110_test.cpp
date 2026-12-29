// Behaviour test for 0x00626110 CTCQuickAccessMenu::ContructItemLists(std::map<long, long>&, ..), linked with the row's object: every item of the map, in the order of
// the keys, gets a menu entry of its own; the item of a quick access place gets the icon of the place; the entry gets its action, its item and the list as parent, a usable
// item gets the list of actions as a child. The manager, the strings, the components and the insertion into a tree stand here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static const void* g_alive[64]; static int g_nalive = 0;         // the objects on the stack that are constructed and not yet destroyed
static void Born(const void* p) { CHECK(g_nalive < 64); g_alive[g_nalive++] = p; }
static void Dead(const void* p) { int i = g_nalive; while (i > 0 && g_alive[i - 1] != p) --i; CHECK(i > 0); if (i > 0) g_alive[i - 1] = g_alive[--g_nalive]; }
static int g_actions16 = 0, g_nblocks = 0, g_freed = 0; static void* g_blocks[256];
void* operator new(unsigned int size) { CHECK(size == 12 || size == 16); g_actions16 += size == 16; CHECK(g_nblocks < 256); return g_blocks[g_nblocks++] = std::malloc(size); }      // a count block, a list node and a parameter have 12 bytes, an action has 16
void operator delete(void* p)
{
    int i = 0; if (p == 0) return;
    while (i < g_nblocks && g_blocks[i] != p) ++i;
    CHECK(i < g_nblocks); if (i == g_nblocks) return;               // only what operator new gave, and once
    g_blocks[i] = g_blocks[--g_nblocks]; ++g_freed; std::free(p);
}
class CCharString {
public:
    const char* Text;
    CCharString(const char* text, long length);
    ~CCharString();
};
CCharString::CCharString(const char* text, long length) : Text(text) { Born(this); CHECK(length == -1); }
CCharString::~CCharString() { Dead(this); }
class CWideString { public: const unsigned short* Text; CWideString(const unsigned short* text); ~CWideString(); };
CWideString::CWideString(const unsigned short* text) : Text(text) { Born(this); }
CWideString::~CWideString() { Dead(this); }
static bool Same(const CCharString& s, const char* text) { return std::strcmp(s.Text, text) == 0; }
struct Info { long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public: T* Data; Info* Count; static void __fastcall DeleteData(void* data); };
static void* g_deleted[32]; static int g_deletes = 0;         // the counted pointers let go of these, in this order
template <class T> void __fastcall CCountedPointer<T>::DeleteData(void* data) { if (g_deletes < 32) g_deleted[g_deletes] = data; ++g_deletes; }
struct Component { void** Table; long Pad[5]; long ActionParam[2]; long Id; };     // the CActionParam part of a component stands at +0x18
namespace NUISystem {
class CList; class CComponent;
class CActionParam { public: CActionParam(); virtual ~CActionParam() { } long Type; };
class CActionParamSLONG : public CActionParam { public: CActionParamSLONG(); virtual ~CActionParamSLONG() { } long Value; };
CActionParam::CActionParam() { } CActionParamSLONG::CActionParamSLONG() { }
class CAction { public: void AddParam(CActionParam* param, CCountedPointer<CAction>& action); };
class CManager {
public:
    static CManager* __fastcall GetInstance();
    CComponent* CreateMenuEntryComponent(const CWideString& name, float x, float y, const CCharString& entry, float a, const CCharString text, float b, CCharString button);
    CComponent* CreateComponent(const CCharString& name, bool flag);
};
}
using namespace NUISystem;
template class CCountedPointer<CAction>; template class CCountedPointer<CComponent>;      // 0x00429F43, 0x00428B10
struct Node { Node* Next; Node* Prev; CActionParamSLONG* Param; };
struct Action { long Type; Node* Params; Node* Things; unsigned char Valid; };
static long g_manager[1];
CManager* __fastcall CManager::GetInstance() { return (CManager*)g_manager; }
static Component g_entries[8], g_icons[8]; static int g_nentries = 0, g_nicons = 0;
static const char* g_templates[8]; static const char* g_iconNames[8];
static void* g_table[160]; static const char* g_buttonText = "";
static void __fastcall Wrong() { ++g_bad; std::printf("a wrong slot\n"); }
CComponent* CManager::CreateMenuEntryComponent(const CWideString& name, float x, float y, const CCharString& entry, float a, const CCharString text, float b, CCharString button)
{
    static const unsigned short invalid[] = { 'I','N','V','A','L','I','D',' ','N','A','M','E',0 };
    CHECK((void*)this == g_manager && std::memcmp(name.Text, invalid, sizeof(invalid)) == 0 && x == 0.0f && y == 1.0f && a == 0.0f && b == 0.0f);
    CHECK(Same(text, g_buttonText) && Same(button, "PC_BUTTON_BASTARD"));
    g_entries[g_nentries].Table = g_table; g_entries[g_nentries].Id = g_nentries; g_templates[g_nentries] = entry.Text;
    return (CComponent*)&g_entries[g_nentries++];
}
CComponent* CManager::CreateComponent(const CCharString& name, bool flag)
{
    CHECK((void*)this == g_manager && !flag);
    g_icons[g_nicons].Table = g_table; g_iconNames[g_nicons] = name.Text;
    return (CComponent*)&g_icons[g_nicons++];
}
struct Shown { Component* Entry; long Type; long Values[3]; int Count; Action* Self; int ParamsBefore; bool Valid; bool NoThings; };      // an action when AddActionOnVisible gets it
static Shown g_shown[16]; static int g_nshown = 0;
static Action* g_paramAction = 0; static void* g_param = 0; static int g_paramsBefore = -1, g_addParams = 0;
static int Count(Node* head) { int n = 0; CHECK(head->Next->Prev == head && head->Prev->Next == head); for (Node* p = head->Next; p != head; p = p->Next) { CHECK(p->Next->Prev == p); ++n; } return n; }
void CAction::AddParam(CActionParam* param, CCountedPointer<CAction>& action)
{
    CHECK(action.Data == this && action.Count->RefCount == 1);
    ++g_addParams; g_paramAction = (Action*)this; g_param = param; g_paramsBefore = Count(((Action*)this)->Params);
}
static CCountedPointer<CComponent>* g_menu = 0; static struct Child { Component* Parent; void* Data; CCountedPointer<CComponent>* Pointer; } g_children[16]; static int g_nchildren = 0;
static Component g_list; static Component* g_listed[8]; static int g_nlisted = 0; static long g_things[8]; static int g_nthings = 0; static bool g_keep = false;
static void __fastcall AddChild(Component* self, int, CCountedPointer<CComponent>* child)
{
    g_children[g_nchildren].Parent = self; g_children[g_nchildren].Data = child->Data; g_children[g_nchildren++].Pointer = child;
    if (g_keep && child != g_menu) ++child->Count->RefCount;
}
static void __fastcall AddThingActionParam(Component* self, int, long thing) { CHECK(self == &g_entries[g_nentries - 1]); g_things[g_nthings++] = thing; }
static void __fastcall AddScrollingChild(Component* self, int, CCountedPointer<CComponent>* child)
{
    CHECK(self == &g_list && child->Count->RefCount == 1 && child->Count->Data == child->Data);
    g_listed[g_nlisted++] = (Component*)child->Data;
    if (g_keep) ++child->Count->RefCount;
}
static void __fastcall AddActionOnVisible(Component* self, int, CCountedPointer<CAction>* action)
{
    Shown& s = g_shown[g_nshown++]; Action* a = (Action*)action->Data;
    CHECK(action->Count->RefCount == 1 && action->Count->Data == a);
    CHECK(g_paramAction == a && g_param == (char*)self + 0x18);
    s.Entry = self; s.Type = a->Type; s.Self = a; s.Count = 0; s.ParamsBefore = g_paramsBefore; s.Valid = a->Valid == 1; s.NoThings = Count(a->Things) == 0;
    CActionParamSLONG model;                                         // the class table that every parameter must name
    for (Node* p = a->Params->Next; p != a->Params; p = p->Next) { CHECK(*(void**)p->Param == *(void**)&model && p->Param->Type == 3 && s.Count < 3); s.Values[s.Count++] = p->Param->Value; }
    CHECK(Count(a->Params) == s.Count);
    if (g_keep) ++action->Count->RefCount;
}
static long g_quick[4]; static long g_inventory[0x220 / 4];     // CTCInventory: the quick access items at +0x148 (up, down, left, right), two maps at +0x1FC and +0x208
static struct Pair { long Type; void* Component; } g_tcs[3] = { { 5, 0 }, { 0x11, g_inventory }, { 0x20, 0 } };
static long g_thing[0x50 / 4]; static long g_self[4]; static CCountedPointer<CComponent> g_actionsList; static Component g_actions; static Info g_actionsInfo;
static void Reset(long up, long down, long left, long right, bool keep)
{
    g_nentries = g_nicons = g_nshown = g_nchildren = g_nlisted = g_nthings = g_deletes = g_addParams = g_actions16 = g_nblocks = g_freed = 0; g_keep = keep;
    g_quick[0] = up; g_quick[1] = down; g_quick[2] = left; g_quick[3] = right;
    std::memset(g_inventory, 0, sizeof(g_inventory)); g_inventory[0x148 / 4] = (long)g_quick; g_inventory[0x14C / 4] = (long)(g_quick + 4);
    g_thing[0x20 / 4] = 1 << 17; g_thing[0x44 / 4] = (long)g_tcs; g_thing[0x48 / 4] = (long)(g_tcs + 3);
    g_self[1] = (long)g_thing; g_list.Table = g_table;
    g_actionsInfo.RefCount = 1; g_actionsInfo.DeleteFunc = CCountedPointer<CComponent>::DeleteData; g_actionsInfo.Data = &g_actions;
    g_actionsList.Data = (CComponent*)&g_actions; g_actionsList.Count = &g_actionsInfo; g_menu = &g_actionsList;
}
static void Tables()
{
    CActionParamSLONG tables;                                        // so that the deleting destructors 0x0041C88F and 0x0047CEBD stand here
    for (int i = 0; i < 160; ++i) g_table[i] = (void*)Wrong;
    g_table[59] = (void*)AddChild; g_table[150] = (void*)AddThingActionParam; g_table[152] = (void*)AddScrollingChild; g_table[153] = (void*)AddActionOnVisible;
}
enum EInventoryActionType { ACTION_NONE, ACTION_USE };
class CTCInventoryItem { public: static EInventoryActionType __fastcall GetUseButtonActionType(long def); };
EInventoryActionType __fastcall CTCInventoryItem::GetUseButtonActionType(long def) { return def & 1 ? ACTION_USE : ACTION_NONE; }
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class T> struct less { }; template <class T> class allocator; template <class T> struct _Select1st; template <class T> struct _Nonconst_traits;
struct TreeNode { bool Black; TreeNode* Parent; TreeNode* Left; TreeNode* Right; long Key; void* Value; };
template <class V, class Tr> struct _Rb_tree_iterator { TreeNode* Node; _Rb_tree_iterator(TreeNode* node) : Node(node) { } };
template <class K, class V, class S, class C, class A> class _Rb_tree {
public:
    TreeNode* Header; unsigned int Size; C Compare;
    typedef _Rb_tree_iterator<V, _Nonconst_traits<V> > iterator;
    iterator insert_unique(iterator position, const V& value);
};
template <class K, class V, class C, class A> class map { public: TreeNode* Header; unsigned int Size; };
}
static std::TreeNode g_nodes[32]; static int g_nnodes = 0;
static std::TreeNode* Insert(std::TreeNode* header, long key, void* value)
{
    std::TreeNode* n = &g_nodes[g_nnodes++]; std::TreeNode *y = header, *x = header->Parent; bool left = true;
    n->Key = key; n->Value = value; n->Left = n->Right = 0; n->Black = true;
    while (x) { y = x; left = key < x->Key; x = left ? x->Left : x->Right; }
    n->Parent = y;
    if (y == header) header->Parent = header->Left = header->Right = n;
    else if (left) { y->Left = n; if (header->Left == y) header->Left = n; }
    else { y->Right = n; if (header->Right == y) header->Right = n; }
    return n;
}
static std::TreeNode* Clear(std::TreeNode* header) { header->Black = false; header->Parent = 0; header->Left = header->Right = header; return header; }
static void* Find(std::TreeNode* header, long key) { for (std::TreeNode* x = header->Parent; x; x = key < x->Key ? x->Left : x->Right) if (x->Key == key) return x->Value; return (void*)-1; }
typedef std::pair<const long, CComponent*> TEntry;
namespace std {
template <class K, class V, class S, class C, class A> typename _Rb_tree<K, V, S, C, A>::iterator _Rb_tree<K, V, S, C, A>::insert_unique(iterator, const V& value)
{
    CHECK(Find(Header, value.first) == (void*)-1 && value.second == 0);
    ++Size; return iterator(Insert(Header, value.first, 0));
}
template class _Rb_tree<long, TEntry, _Select1st<TEntry>, less<long>, allocator<TEntry> >;
}
typedef std::map<long, long, std::less<long>, std::allocator<std::pair<const long, long> > > TItems;
class CTCQuickAccessMenu {
    void ContructItemLists(TItems& items, CList* list, CComponent* owner, CCountedPointer<CComponent>& actions);
    friend void Run(TItems&);
};
void Run(TItems& items) { ((CTCQuickAccessMenu*)g_self)->ContructItemLists(items, (CList*)&g_list, 0, g_actionsList); CHECK(g_nalive == 0); }
static std::TreeNode g_itemHeader, g_menuHeader, g_iconHeader; static TItems g_items;
static void Begin(long up, long down, long left, long right, bool keep)
{
    Reset(up, down, left, right, keep); g_nnodes = 0; g_items.Header = Clear(&g_itemHeader); g_items.Size = 0;
    g_inventory[0x1FC / 4] = (long)Clear(&g_menuHeader); g_inventory[0x208 / 4] = (long)Clear(&g_iconHeader);
}
static void Item(long def, long count) { Insert(&g_itemHeader, def, (void*)count); ++g_items.Size; }
int main()
{
    int i; Tables();
    for (int keep = 0; keep < 2; ++keep) {
        static const long keys[6] = { 7, 12, 30, 41, 98, 99 }, counts[6] = { 2, 5, 1, 3, 8, 9 };
        static const char* icons[4] = { "UI_ASSIGNED_RIGHT_ITEM_ICON", "UI_ASSIGNED_LEFT_ITEM_ICON", "UI_ASSIGNED_UP_ITEM_ICON", "UI_ASSIGNED_DOWN_ITEM_ICON" };
        static const long places[4] = { 3, 2, 0, 1 };
        int child = 0;
        Begin(30, 41, 12, 7, keep != 0);
        Item(30, 1); Item(7, 2); Item(12, 5); Item(99, 9); Item(41, 3); Item(98, 8);              // steps down to the left, up to the right and up from a right child
        Insert(&g_menuHeader, 12, &g_actions); Insert(&g_iconHeader, 2, &g_actions);             // these two keys are there already
        Run(g_items);
        CHECK(g_actions16 == 6 && g_nentries == 6 && g_nicons == 4 && g_nshown == 6 && g_nlisted == 6 && g_nthings == 6 && g_addParams == 6 && g_nchildren == 4 + 3);
        for (i = 0; i < 6; ++i) {
            CHECK(std::strcmp(g_templates[i], keys[i] & 1 ? "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS" : "UI_WEAPON_MENU_ENTRY_TEMPLATE") == 0);
            CHECK(Find(&g_menuHeader, keys[i]) == &g_entries[i] && g_things[i] == keys[i] && g_listed[i] == &g_entries[i]);
            CHECK(g_shown[i].Entry == &g_entries[i] && g_shown[i].Type == 2006 && g_shown[i].Count == 2 && g_shown[i].Values[0] == keys[i] && g_shown[i].Values[1] == counts[i]);
            CHECK(g_shown[i].ParamsBefore == 1 && g_shown[i].Valid && g_shown[i].NoThings);
            if (i < 4) {
                CHECK(std::strcmp(g_iconNames[i], icons[i]) == 0 && Find(&g_iconHeader, places[i]) == &g_icons[i]);
                CHECK(g_children[child].Parent == &g_entries[i] && g_children[child].Data == &g_icons[i]); ++child;
            }
            if (keys[i] & 1) { CHECK(g_children[child].Parent == &g_entries[i] && g_children[child].Pointer == &g_actionsList); ++child; }
        }
        CHECK(g_actionsInfo.RefCount == 1);
        if (keep) CHECK(g_deletes == 0 && g_freed == 0);
        else {                                                       // nobody else holds them: icon, action, entry
            CHECK(g_deletes == 4 + 6 + 6 && g_freed == g_deletes);
            CHECK(g_deleted[0] == &g_icons[0] && g_deleted[1] == g_shown[0].Self && g_deleted[2] == &g_entries[0] && g_deleted[3] == &g_icons[1]);
            CHECK(g_deleted[6] == &g_icons[2] && g_deleted[9] == &g_icons[3] && g_deleted[12] == g_shown[4].Self && g_deleted[15] == &g_entries[5]);
        }
    }
    Begin(12, 12, 12, 12, false); Item(12, 1); Run(g_items);          // one item in every place: only the left icon
    CHECK(g_nicons == 1 && std::strcmp(g_iconNames[0], "UI_ASSIGNED_LEFT_ITEM_ICON") == 0 && Find(&g_iconHeader, 2) == &g_icons[0] && Find(&g_iconHeader, 3) == (void*)-1);
    Begin(1, 2, 3, 4, false); g_thing[0x20 / 4] = ~(1 << 17); Run(g_items);      // no item, no inventory
    CHECK(g_nentries == 0 && g_nchildren == 0 && g_nlisted == 0 && g_deletes == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00626110_TEST PASS\n");
    return 0;
}
