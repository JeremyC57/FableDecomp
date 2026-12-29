// Behaviour test for 0x00626750 CTCQuickAccessMenu::ContructItemLists(std::vector<std::pair<long, long> >&, ..), linked with the row's object: every item of the vector
// gets a menu entry with a text of its own; the item of a quick access place gets the icon of the place; the entry gets two actions, its item, the list as parent and the
// list of actions as a child. The manager, the strings, the components and the map's operator[] stand here.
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
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class T> struct less { }; template <class T> class allocator;
template <class K, class V, class C, class A> class map { public: V& operator[](const K& key); };
template <class T, class A> class vector { public: T* Start; T* Finish; T* End; };
}
typedef std::pair<long, long> TItem; typedef std::vector<TItem, std::allocator<TItem> > TItems;
static struct Slot { long Key; CComponent* Value; } g_maps[2][8]; static int g_sizes[2];          // the menu entries, the icons
static CComponent*& At(void* self, long key)
{
    int m = self == &g_inventory[0x1FC / 4] ? 0 : 1, i;
    CHECK(self == &g_inventory[(m ? 0x208 : 0x1FC) / 4]);
    for (i = 0; i < g_sizes[m]; ++i) if (g_maps[m][i].Key == key) return g_maps[m][i].Value;
    g_maps[m][i].Key = key; g_maps[m][i].Value = 0; ++g_sizes[m]; return g_maps[m][i].Value;
}
namespace std {
template <class K, class V, class C, class A> V& map<K, V, C, A>::operator[](const K& key) { return At(this, key); }
template class map<long, CComponent*, less<long>, allocator<pair<const long, CComponent*> > >;     // 0x005949C3
}
static void* Find(int m, long key) { for (int i = 0; i < g_sizes[m]; ++i) if (g_maps[m][i].Key == key) return g_maps[m][i].Value; return (void*)-1; }
class CTCQuickAccessMenu {
    void ContructItemLists(TItems& items, CList* list, CComponent* owner, CCountedPointer<CComponent>& actions);
    friend void Run(TItem*, int);
};
void Run(TItem* items, int n)
{
    TItems v; v.Start = items; v.Finish = items + n; v.End = items + n + 1; g_sizes[0] = g_sizes[1] = 0;
    ((CTCQuickAccessMenu*)g_self)->ContructItemLists(v, (CList*)&g_list, 0, g_actionsList);
    CHECK(g_nalive == 0 && v.Start == items && v.Finish == items + n);
}
int main()
{
    int i; Tables(); g_buttonText = "UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT";
    TItem items[6] = { { 41, 4 }, { 12, 2 }, { 7, 5 }, { 30, 6 }, { 98, 8 }, { 99, 9 } };
    for (int keep = 0; keep < 2; ++keep) {
        static const char* icons[4] = { "UI_ASSIGNED_DOWN_ITEM_ICON", "UI_ASSIGNED_LEFT_ITEM_ICON", "UI_ASSIGNED_RIGHT_ITEM_ICON", "UI_ASSIGNED_UP_ITEM_ICON" };
        static const long places[4] = { 1, 2, 3, 0 };
        int child = 0;
        Reset(30, 41, 12, 7, keep != 0); Run(items, 5);
        CHECK(g_actions16 == 10 && g_nentries == 5 && g_nicons == 4 && g_nshown == 10 && g_nlisted == 5 && g_nthings == 5 && g_addParams == 10 && g_nchildren == 4 + 5);
        for (i = 0; i < 5; ++i) {
            const Shown &name = g_shown[2 * i], &icon = g_shown[2 * i + 1];
            CHECK(std::strcmp(g_templates[i], "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS") == 0);
            CHECK(Find(0, items[i].first) == &g_entries[i] && g_things[i] == items[i].first && g_listed[i] == &g_entries[i]);
            CHECK(name.Entry == &g_entries[i] && name.Type == 2006 && name.Count == 2 && name.Values[0] == items[i].first && name.Values[1] == 1 && name.ParamsBefore == 1);
            CHECK(icon.Entry == &g_entries[i] && icon.Type == 2012 && icon.Count == 1 && icon.Values[0] == items[i].first && icon.ParamsBefore == 1);
            CHECK(name.Valid && name.NoThings && icon.Valid && icon.NoThings);
            if (i < 4) {
                CHECK(std::strcmp(g_iconNames[i], icons[i]) == 0 && Find(1, places[i]) == &g_icons[i]);
                CHECK(g_children[child].Parent == &g_entries[i] && g_children[child].Data == &g_icons[i]); ++child;
            }
            CHECK(g_children[child].Parent == &g_entries[i] && g_children[child].Pointer == &g_actionsList); ++child;
        }
        CHECK(g_sizes[0] == 5 && g_sizes[1] == 4 && g_actionsInfo.RefCount == 1);
        if (keep) CHECK(g_deletes == 0 && g_freed == 0);
        else {                                                       // nobody else holds them: icon, the second action, the first one, entry
            CHECK(g_deletes == 4 + 10 + 5 && g_freed == g_deletes);
            CHECK(g_deleted[0] == &g_icons[0] && g_deleted[1] == g_shown[1].Self && g_deleted[2] == g_shown[0].Self && g_deleted[3] == &g_entries[0]);
            CHECK(g_deleted[4] == &g_icons[1] && g_deleted[8] == &g_icons[2] && g_deleted[12] == &g_icons[3] && g_deleted[18] == &g_entries[4]);
        }
    }
    Reset(12, 12, 12, 12, false); Run(items + 1, 1);                  // one item in every place: only the left icon
    CHECK(g_nicons == 1 && std::strcmp(g_iconNames[0], "UI_ASSIGNED_LEFT_ITEM_ICON") == 0 && g_sizes[1] == 1 && Find(1, 2) == &g_icons[0]);
    Reset(1, 2, 3, 4, false); g_thing[0x20 / 4] = ~(1 << 17); Run(items, 0);     // no item, no inventory
    CHECK(g_nentries == 0 && g_nchildren == 0 && g_nlisted == 0 && g_deletes == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00626750_TEST PASS\n");
    return 0;
}
