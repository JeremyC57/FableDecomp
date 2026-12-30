// Behaviour test of 0x0056AD40, run on the object of the row: the whole menu of the boasts is built: a branch for every quest with a card and boasts, an entry for every boast with its text and its action; boasts of a group are kept with their entries; the hero stops what he does
#define ROW "0056ad40"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static void Entry(long* thing, int key, long component, bool over) { long* p = (long*)thing[0x11]; int n = (thing[0x12] - thing[0x11]) / 8, i; for (i = 0; i < n; ++i) if (p[2 * i] == key) { if (over) p[2 * i + 1] = component; return; } long* q = (long*)calloc(40, 8); if (!n) { q[0] = -5; q[1] = 0x660; n = 1; } else memcpy(q, p, n * 8); for (i = n; q[2 * i - 2] > key; --i) { q[2 * i] = q[2 * i - 2]; q[2 * i + 1] = q[2 * i - 1]; } q[2 * i] = key; q[2 * i + 1] = component; thing[0x11] = (long)q; thing[0x12] = (long)(q + 2 * n + 2); }
// the bit of the component and its entry in the sorted list, with a strange entry just below and just above it
static void Components(long* thing, int key, void* component) { Entry(thing, key - 1, 0x661, false); Entry(thing, key + 1, 0x662, false); Entry(thing, key, (long)component, true); thing[8 + key / 32] |= 1L << key % 32; }
static char g_log[40000], g_want[40000]; static int g_len, g_wlen, g_wide, g_refs, g_next; static bool g_blocking; static void* g_self; static void* g_gui; static void* g_quests; static void* g_hero;
#include <stdarg.h>
static void Say(const char* f, ...) { FillHeap(); va_list a; va_start(a, f); if (g_len < 39000) g_len += vsprintf(g_log + g_len, f, a); }
static void Want(const char* f, ...) { va_list a; va_start(a, f); g_wlen += vsprintf(g_want + g_wlen, f, a); }
#define SAID do { if (strcmp(g_log, g_want)) { ++g_bad; int i = 0; while (g_log[i] && g_log[i] == g_want[i]) ++i; printf("%s line %d: at %d: ran ...%.120s\n   expected ...%.120s\n", ROW, __LINE__, i, g_log + (i > 20 ? i - 20 : 0), g_want + (i > 20 ? i - 20 : 0)); } g_log[0] = g_want[0] = 0; g_len = g_wlen = 0; } while (0)
// a boast: number, wager, reward, script, text, title, group; a quest: its script, the card, its boasts
struct SBoast { long Id, Cost, Reward; const char* Script; const char* Text; const char* Title; long Group; }; struct SQuest { const char* Name; void* Card; int Count; const SBoast* Boasts; };
static const SQuest* g_list; static int g_n; static const SQuest* Quest(const char* name) { for (int i = 0; i < g_n; ++i) if (!strcmp(g_list[i].Name, name)) return g_list + i; ++g_bad; return g_list; }
static void Fill(long* head, const SQuest* q) { for (int i = 0; i < q->Count; ++i) { long* n = (long*)malloc(0x28); const SBoast& b = q->Boasts[i]; n[0] = (long)head; n[1] = head[1]; *(long**)head[1] = n; head[1] = (long)n; n[2] = b.Id; n[3] = b.Cost; n[4] = b.Reward; n[5] = (long)strdup(b.Script); n[6] = (long)strdup(b.Text); n[7] = (long)strdup(b.Title); n[8] = 0; n[9] = b.Group; ++g_live; g_wide += 2; } }
static void CopyBoast(long* to, const long* from) { memcpy(to, from, 32); for (int i = 3; i < 6; ++i) to[i] = (long)strdup((const char*)from[i]); ++g_live; g_wide += 2; }
// a component is known by its number; slot 144 is SetValue of a text and AddScrollingChild of a list
struct SComp { void** Table; int Id; long Rest[8]; }; static void* g_plain[160]; static void* g_text[160]; static SComp g_comp[200];
static SComp* NewComp(bool text) { SComp* c = g_comp + g_next; c->Table = text ? g_text : g_plain; c->Id = ++g_next; return c; }
static void __fastcall Offsets(SComp* c, int, long n) { Say("c%d offsets %ld; ", c->Id, n); }
static void __fastcall AddOffsets(SComp* c, int, SComp** o) { Say("c%d row c%d; ", c->Id, (*o)->Id); }
static void __fastcall Child(SComp* c, int, SComp** o) { Say("c%d child c%d; ", c->Id, (*o)->Id); }
static void __fastcall Scroll(SComp* c, int, SComp** o) { Say("c%d scroll c%d; ", c->Id, (*o)->Id); }
static void __fastcall SetValue(SComp* c, int, char** v, bool a, bool b) { Say("c%d text [%s] %d %d; ", c->Id, *v, a, b); }
static void __fastcall Param(SComp* c, int, char* p) { Say("c%d param %d; ", c->Id, p - (char*)c); }
static void __fastcall Init(SComp* c, int) { Say("c%d init; ", c->Id); }
static void __fastcall State(SComp* c, int, long s) { Say("c%d state %ld; ", c->Id, s); }
static bool Both(SComp** p, int n) { for (int i = 0; i < n; ++i) if (p[i] != g_comp + i % 2) return false; return true; }
static void Act(SComp* c, long** a, const char* how) { Say("c%d %s %ld(", c->Id, how, (*a)[0]); long* h = (long*)(*a)[1]; for (long* n = (long*)h[0]; n != h; n = (long*)n[0]) { long* p = (long*)n[2]; if (((long**)n[0])[1] != n || ((long**)n[1])[0] != n || p[0] == 0x5A5A5A5A) ++g_bad; if (p[1] == 3) Say("%ld,", p[2]); else Say("%s,", (char*)p[2]); } Say("); "); }
static void __fastcall Back(SComp* c, int, long** a) { Act(c, a, "back"); }
static void __fastcall Action(SComp* c, int, long** a) { Act(c, a, "does"); }
static void __fastcall Quick(void* self, int, bool all) { Say("quick update %d; ", all); }
// a tree node is {colour, parent, left, right, value}; the tree {head, count}: enough of _M_insert for a search, without the balance
static long* Insert(long* tree, long* y, const long* v, bool left) { int size = v[0] < 0x1000 ? 16 : v[1] > 0x1000 ? 8 : 36; long* n = (long*)calloc(1, 16 + size); long* h = (long*)tree[0]; n[1] = (long)y; if (size == 36) { n[4] = v[0]; CopyBoast(n + 5, v + 1); } else if (size == 16) { Say("group %ld with %d, c%d; ", v[0], (v[2] - v[1]) / 4, (*(SComp**)v[1])->Id); n[4] = v[0]; int b = v[2] - v[1]; n[5] = (long)malloc(b); memcpy((void*)n[5], (void*)v[1], b); n[6] = n[7] = n[5] + b; } else { Say("entry c%d takes c%d; ", ((SComp*)v[0])->Id, ((SComp*)v[1])->Id); memcpy(n + 4, v, 8); }
    if (y == h) h[1] = h[2] = h[3] = (long)n; else if (left || v[0] < y[4]) { y[2] = (long)n; if (h[2] == (long)y) h[2] = (long)n; } else { y[3] = (long)n; if (h[3] == (long)y) h[3] = (long)n; } ++tree[1]; return n; }
// what one boast of a quest has to give; the numbers of the components go on from `next`
static int WantBoast(int next, int sub, const SQuest& q, const SBoast& b)
{
    int e = next, d = next + 1, back = next + 2, text = next + 3, take = next + 4; Want("c%d = entry [%s] 0 1 PC_MENU_ENTRY_BRANCH_TEMPLATE 0 [] 15 PC_BUTTON_BASTARD; c%d row c%d; c%d = new PC_BOAST_SUB_LIST 0; c%d child c%d; c%d = new PC_BOAST_BACKDROP 0; c%d child c%d; ", e, b.Title, sub, e, d, e, d, back, e, back);
    Want("c%d = new PC_BOAST_DESCRIPTION_TEXT 0; c%d text [$QUEST: Quest %s\n$BOAST: %s\n$WAGER: %ld $GOLD, $REWARD: %ld $GOLD\n] 1 1; c%d child c%d; ", text, text, q.Name, b.Text, b.Cost, b.Reward, e, text);
    Want("c%d = entry [$TAKE_BOAST] 0 1 PC_MENU_ENTRY_TEMPLATE 0 [] 15 PC_BUTTON_BASTARD; c%d does 4(%ld,%s,); ", take, take, b.Id, b.Script); if (q.Count > 1) Want("c%d does 38(); c%d param 24; ", take, e); if (q.Count > 1 && b.Group) Want("entry c%d takes c%d; ", e, take); if (q.Count > 1 && b.Group && b.Id != 13) Want("group %ld with 1, c%d; ", b.Group, e); Want("c%d scroll c%d; ", d, take); return next + 5;
}
class CTCBoastUI;
class CMainGameComponent;
namespace NUISystem { class CList; }
template <class> class CCountedPointer;
class CCPPointerInfo;
class CCharString;
class CWideString;
class CQuestManager;
template <class> class CTBaseSingletonNoDefaultAlloc;
class CPlayerGui;
namespace NUISystem { class CMenuEntry; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
namespace std { struct _Rb_tree_node_base; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace NUISystem { class CComponent; }
class CPlayer;
enum EPlayerMode { };
class CTCFireballSpell;
class CTCCombat;
class CThingPlayerCreature;
class CPlayerManager;
class CTCBase;
namespace NUISystem { class CAction; }
namespace NUISystem { class CActionParamString; }
namespace NGameText { class CDataBank; }
namespace NUISystem { class CManager; }
class CTCQuestCard;
class CThing;
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
class CTCQuickAccessMenu;
namespace NUISystem { class CManager { public: NUISystem::CComponent * CreateMenuEntryComponent(CWideString const & a0, float a1, float a2, CCharString const & a3, float a4, const CCharString a5, float a6, CCharString a7); public: NUISystem::CComponent * CreateComponent(CCharString const & a0, bool a1); public: static NUISystem::CManager * __fastcall GetInstance();  friend int __cdecl ::main(); }; }
class CTCBoastUI { public: void Activate();  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static CMainGameComponent * PMainGameComponent;  friend int __cdecl ::main(); };
template<> class CCountedPointer<NUISystem::CList> { public: void ShareData(NUISystem::CList * a0, CCPPointerInfo * a1); public: ~CCountedPointer();  public: void* Data; long* Info; friend int __cdecl ::main(); };
class CCharString { public: ~CCharString(); public: CWideString ToWideString() const; public: CCharString(char const * a0, long a1); public: CCharString(CCharString const & a0);  public: char* Text; friend int __cdecl ::main(); };
class CWideString { public: ~CWideString(); public: CWideString const & operator+=(CWideString const & a0); public: CWideString const & operator=(CWideString const & a0); public: CWideString(unsigned short const * a0); public: CWideString(); public: CWideString(CWideString const & a0);  public: char* V; void Set(const char* a, const char* b = "") { char* n = (char*)malloc(strlen(a) + strlen(b) + 1); strcpy(n, a); strcat(n, b); free(V); V = n; } friend int __cdecl ::main(); };
class CQuestManager { public: class CBoast; public: CThing * GetActiveQuestCardFromScriptName(CCharString const & a0) const; public: void GetBoastsForScript(CCharString const & a0, std::list<CQuestManager::CBoast, std::allocator<CQuestManager::CBoast> > & a1) const;  friend int __cdecl ::main(); };
class CQuestManager::CBoast { public: CBoast(CQuestManager::CBoast const & a0);  public: long v[8]; friend int __cdecl ::main(); };
template<> class CCountedPointer<CQuestManager> {  public: void* Data; long* Info; friend int __cdecl ::main(); };
template<> class CTBaseSingletonNoDefaultAlloc<CQuestManager> { private: static CCountedPointer<CQuestManager> PClass;  friend int __cdecl ::main(); };
class CPlayerGui { public: void ForceClearGui(); public: void Close(bool a0);  friend int __cdecl ::main(); };
template<> class CCountedPointer<CPlayerGui> {  public: void* Data; long* Info; friend int __cdecl ::main(); };
template<> class CTBaseSingletonNoDefaultAlloc<CPlayerGui> { private: static CCountedPointer<CPlayerGui> PClass;  friend int __cdecl ::main(); };
namespace std { template<> class _Rb_tree<NUISystem::CMenuEntry *, std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast>, std::_Select1st<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast> >, std::less<NUISystem::CMenuEntry *>, std::allocator<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast> > > { private: std::_Rb_tree_iterator<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast>, std::_Nonconst_traits<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast> > > _M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast> const & a2, std::_Rb_tree_node_base * a3);  friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast>, std::_Nonconst_traits<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast> > > {  public: long* Node; _Rb_tree_iterator(long* node) : Node(node) { } friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_tree<long, std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > >, std::_Select1st<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > >, std::less<long>, std::allocator<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > > > { private: std::_Rb_tree_iterator<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > >, std::_Nonconst_traits<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > > > _M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > const & a2, std::_Rb_tree_node_base * a3);  friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > >, std::_Nonconst_traits<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > > > {  public: long* Node; _Rb_tree_iterator(long* node) : Node(node) { } friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_tree<NUISystem::CMenuEntry *, std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *>, std::_Select1st<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> >, std::less<NUISystem::CMenuEntry *>, std::allocator<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> > > { private: std::_Rb_tree_iterator<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> > > _M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> const & a2, std::_Rb_tree_node_base * a3);  friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> > > {  public: long* Node; _Rb_tree_iterator(long* node) : Node(node) { } friend int __cdecl ::main(); }; }
class CPlayer { public: void AddMode(EPlayerMode a0, bool a1); public: CThingPlayerCreature * GetPControlledCreature() const;  friend int __cdecl ::main(); };
class CTCFireballSpell { public: void CancelMove();  friend int __cdecl ::main(); };
class CTCCombat { public: void UnsetBlocking(); public: bool IsBlocking() const;  friend int __cdecl ::main(); };
class CPlayerManager { public: CPlayer & GetMainPlayer();  friend int __cdecl ::main(); };
class CTCBase { protected: CPlayerManager & GetPlayerManager();  friend int __cdecl ::main(); };
template<> class CCountedPointer<NUISystem::CComponent> { public: ~CCountedPointer(); public: CCountedPointer(NUISystem::CComponent * a0);  public: void* Data; long* Info; friend int __cdecl ::main(); };
namespace NUISystem { class CAction { public: CAction();  public: long v[4]; friend int __cdecl ::main(); }; }
template<> class CCountedPointer<NUISystem::CAction> { public: ~CCountedPointer(); public: CCountedPointer(NUISystem::CAction * a0);  public: void* Data; long* Info; friend int __cdecl ::main(); };
namespace NUISystem { class CActionParamString { public: CActionParamString(CWideString & a0);  public: long v[3]; friend int __cdecl ::main(); }; }
namespace NGameText { class CDataBank { public: CWideString const GetTextBySymbol(CCharString const & a0) const;  friend int __cdecl ::main(); }; }
class CTCQuestCard { public: CWideString GetQuestName() const;  friend int __cdecl ::main(); };
class CTCQuickAccessMenu { public: void Deactivate();  friend int __cdecl ::main(); };
CMainGameComponent * CMainGameComponent::PMainGameComponent;
void __cdecl operator delete(void * a0) { free(a0); }
void CCountedPointer<NUISystem::CList>::ShareData(NUISystem::CList * a0, CCPPointerInfo * a1) { if (Data || Info) ++g_bad; Data = a0; Info = (long*)a1; ++g_refs; }
CCharString::~CCharString() { free(Text); Text = 0; --g_live; }
CWideString::~CWideString() { free(V); V = 0; --g_wide; }
CQuestManager::CBoast::CBoast(CQuestManager::CBoast const & a0) { CopyBoast((long*)this, (const long*)&a0); }
CCountedPointer<CQuestManager> CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass;
CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass;
std::_Rb_tree_iterator<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast>, std::_Nonconst_traits<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast> > > std::_Rb_tree<NUISystem::CMenuEntry *, std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast>, std::_Select1st<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast> >, std::less<NUISystem::CMenuEntry *>, std::allocator<std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast> > >::_M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<NUISystem::CMenuEntry *const, CQuestManager::CBoast> const & a2, std::_Rb_tree_node_base * a3) { return Insert((long*)this, (long*)a1, (const long*)&a2, a3 != 0 || a0 != 0); }
std::_Rb_tree_iterator<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > >, std::_Nonconst_traits<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > > > std::_Rb_tree<long, std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > >, std::_Select1st<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > >, std::less<long>, std::allocator<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > > >::_M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > const & a2, std::_Rb_tree_node_base * a3) { return Insert((long*)this, (long*)a1, (const long*)&a2, a3 != 0 || a0 != 0); }
std::_Rb_tree_iterator<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> > > std::_Rb_tree<NUISystem::CMenuEntry *, std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *>, std::_Select1st<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> >, std::less<NUISystem::CMenuEntry *>, std::allocator<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> > >::_M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> const & a2, std::_Rb_tree_node_base * a3) { return Insert((long*)this, (long*)a1, (const long*)&a2, a3 != 0 || a0 != 0); }
void CPlayer::AddMode(EPlayerMode a0, bool a1) { if ((long)this != 0xa00) ++g_bad; Say("mode %d %d; ", (int)a0, a1); }
void CTCFireballSpell::CancelMove() { if ((long)this != 0xc00) ++g_bad; Say("cancel; "); }
void CTCCombat::UnsetBlocking() { if ((long)this != 0xb00) ++g_bad; Say("open; "); }
bool CTCCombat::IsBlocking() const { if ((long)this != 0xb00) ++g_bad; Say("blocking?; "); return g_blocking; }
CThingPlayerCreature * CPlayer::GetPControlledCreature() const { if ((long)this != 0xa00) ++g_bad; Say("hero; "); return (CThingPlayerCreature*)g_hero; }
CPlayer & CPlayerManager::GetMainPlayer() { if ((long)this != 0x900) ++g_bad; return *(CPlayer*)0xa00; }
CPlayerManager & CTCBase::GetPlayerManager() { if ((void*)this != g_self) ++g_bad; Say("players; "); return *(CPlayerManager*)0x900; }
CCountedPointer<NUISystem::CList>::~CCountedPointer() { if (Data) --g_refs; }
CCountedPointer<NUISystem::CComponent>::~CCountedPointer() { if (Data) --g_refs; }
CCountedPointer<NUISystem::CAction>::~CCountedPointer() { if (Data) --g_refs; }
NUISystem::CActionParamString::CActionParamString(CWideString & a0) { v[0] = 0; v[1] = 99; v[2] = (long)strdup(a0.V); }
CWideString CCharString::ToWideString() const { CWideString r; r.Set(Text); return r; }
CWideString __fastcall GFIntToWideString(long a0) { char b[20]; sprintf(b, "%ld", a0); CWideString r; r.Set(b); return r; }
CWideString const & CWideString::operator+=(CWideString const & a0) { Set(V, a0.V); return *this; }
CWideString const & CWideString::operator=(CWideString const & a0) { Set(a0.V); return *this; }
CWideString __fastcall operator+(CWideString const & a0, CWideString const & a1) { CWideString r; r.Set(a0.V, a1.V); return r; }
CWideString const NGameText::CDataBank::GetTextBySymbol(CCharString const & a0) const { CWideString r; if ((long)this != 0x4400) ++g_bad; r.Set("$", a0.Text + 14); return r; }
CWideString::CWideString(unsigned short const * a0) { char b[80]; int i = 0; do b[i] = (char)a0[i]; while (a0[i++]); V = strdup(b); ++g_wide; }
CWideString::CWideString() { V = strdup(""); ++g_wide; }
CWideString::CWideString(CWideString const & a0) { V = strdup(a0.V); ++g_wide; }
CCountedPointer<NUISystem::CAction>::CCountedPointer(NUISystem::CAction * a0) { Data = a0; Info = (long*)a0; ++g_refs; }
NUISystem::CAction::CAction() { long* n = (long*)malloc(12); n[0] = n[1] = (long)n; v[0] = 0; v[1] = (long)n; v[2] = v[3] = 0; }
void * __cdecl operator new(unsigned int a0) { return memset(malloc(a0), 0x5A, a0); }
CCountedPointer<NUISystem::CComponent>::CCountedPointer(NUISystem::CComponent * a0) { Data = a0; Info = (long*)a0; ++g_refs; }
NUISystem::CComponent * NUISystem::CManager::CreateMenuEntryComponent(CWideString const & a0, float a1, float a2, CCharString const & a3, float a4, const CCharString a5, float a6, CCharString a7) { if ((long)this != 0x3300) ++g_bad; SComp* c = NewComp(false); Say("c%d = entry [%s] %d %d %s %d [%s] %d %s; ", c->Id, a0.V, (int)a1, (int)a2, a3.Text, (int)a4, a5.Text, (int)a6, a7.Text); return (NUISystem::CComponent*)c; }
CWideString CTCQuestCard::GetQuestName() const { CWideString r; r.Set("Quest ", (const char*)this); return r; }
CThing * CQuestManager::GetActiveQuestCardFromScriptName(CCharString const & a0) const { Say("card %s; ", a0.Text); return (CThing*)Quest(a0.Text)->Card; }
NUISystem::CComponent * NUISystem::CManager::CreateComponent(CCharString const & a0, bool a1) { if ((long)this != 0x3300) ++g_bad; SComp* c = NewComp(!strcmp(a0.Text, "PC_BOAST_DESCRIPTION_TEXT")); Say("c%d = new %s %d; ", c->Id, a0.Text, a1); return (NUISystem::CComponent*)c; }
CCharString::CCharString(char const * a0, long a1) { Text = strdup(a0); if (a1 != -1) ++g_bad; ++g_live; }
NUISystem::CManager * __fastcall NUISystem::CManager::GetInstance() { Say("manager; "); return (NUISystem::CManager*)0x3300; }
void CPlayerGui::ForceClearGui() { if ((void*)this != g_gui) ++g_bad; Say("clear; "); }
void CPlayerGui::Close(bool a0) { if ((void*)this != g_gui) ++g_bad; Say("close %d; ", a0); }
void CQuestManager::GetBoastsForScript(CCharString const & a0, std::list<CQuestManager::CBoast, std::allocator<CQuestManager::CBoast> > & a1) const { if ((void*)this != g_quests) ++g_bad; Say("boasts %s; ", a0.Text); { long* h = *(long**)&a1; if (h[0] != (long)h || h[1] != (long)h) ++g_bad; } Fill(*(long**)&a1, Quest(a0.Text)); }
CCharString::CCharString(CCharString const & a0) { Text = strdup(a0.Text); ++g_live; }
void CTCQuickAccessMenu::Deactivate() { Say("quick off; "); }
int main()
{
    static long self[0x10], owner[0x60], quick[2], gui[0x50], game[0x10], quests[0x20], hero[0x60], card[2][0x60]; static void* qt[30]; qt[26] = (void*)Quick; quick[0] = (long)qt; Components(owner, 0xf6, quick); self[1] = (long)owner; long map[4] = { 0, 0, (long)map, (long)map }; self[3] = (long)map; g_self = self; g_gui = gui; g_quests = quests; CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass.Data = gui; CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass.Data = quests; CMainGameComponent::PMainGameComponent = (CMainGameComponent*)game; game[5] = 0x4400;
    void** all[2] = { g_plain, g_text }; for (int i = 0; i < 2; ++i) { void** t = all[i]; t[156] = (void*)Offsets; t[152] = (void*)AddOffsets; t[68] = (void*)Back; t[66] = (void*)Action; t[59] = (void*)Child; t[144] = i ? (void*)SetValue : (void*)Scroll; t[151] = (void*)Param; t[43] = (void*)Init; t[48] = (void*)State; }
    static const SBoast one[4] = { { 11, 100, 200, "SA", "without a scratch", "Unhurt", 7 }, { 12, 50, 60, "SB", "in the nude", "Naked", 0 }, { 13, 5, 6, "SC", "in time", "Fast", 7 }, { 14, 7, 8, "SE", "at night", "Dark", 8 } }, two[1] = { { 21, 1, 2, "SD", "alone", "Alone", 9 } }; Components(card[0], 0x6c, (void*)"A"); Components(card[1], 0x6c, (void*)"D");
    static const SQuest list[5] = { { "A", card[0], 4, one }, { "B", 0, 1, two }, { "C", card[0], 0, 0 }, { "D", card[1], 1, two }, { "none", 0, 0, 0 } }; g_list = list; g_n = 5;
    // the running quests: {next, back, quest, -}; a quest is {-, its information with the script at +8, does it have a script}
    static long node[6][4], quest[5][3], info[5][3]; for (int q = 0; q < 6; ++q) { node[q][0] = (long)node[(q + 1) % 6]; if (q) { node[q][2] = (long)quest[q - 1]; quest[q - 1][1] = (long)info[q - 1]; quest[q - 1][2] = q < 5; info[q - 1][2] = (long)list[q - 1].Name; } } quests[14] = (long)node[0];
    CTCBoastUI* s = (CTCBoastUI*)self; ((char*)gui)[0xfd] = 1; (Dirty(), s)->Activate(); SAID; ((char*)gui)[0xfd] = 0; ((char*)gui)[0xf6] = 1; (Dirty(), s)->Activate(); SAID; ((char*)gui)[0xf6] = 0;
    // nobody offers a boast
    node[0][0] = (long)node[3]; node[3][0] = (long)node[5]; ((char*)self)[0x2a] = 1; (Dirty(), s)->Activate(); Want("quick off; quick update 1; boasts C; "); SAID; CHECK(((char*)self)[0x2a] == 0 && ((char*)self)[0x18] == 0 && g_live == 0 && g_wide == 0); node[0][0] = (long)node[1]; node[3][0] = (long)node[4];
    ((char*)self)[0x2a] = 1; Components(hero, 0x30, (void*)0xb00); Components(hero, 0x9d, (void*)0xc00); g_hero = hero; g_blocking = true; (Dirty(), s)->Activate(); Want("quick off; quick update 1; boasts A; boasts B; boasts C; boasts D; close 1; clear; manager; c1 = new UI_MOUSE_POINTER 0; c2 = new PC_BOAST_LIST 0; c2 offsets 3; ");
    int next = 3; for (int k = 0; k < 4; ++k) { const SQuest& q = list[k]; Want("card %s; ", q.Name); if (k == 1) continue; Want("boasts %s; ", q.Name); if (!q.Count) continue; int branch = next, sub = next + 1; Want("c%d = entry [Quest %s] 0 1 PC_MENU_ENTRY_BRANCH_TEMPLATE 0 [] 15 PC_BUTTON_BASTARD; c2 row c%d; c%d back 3002(); c%d = new PC_BOAST_SUB_LIST 0; c%d child c%d; c%d offsets %d; ", branch, q.Name, branch, branch, sub, branch, sub, sub, q.Count); next += 2; for (int b = 0; b < q.Count; ++b) next = WantBoast(next, sub, q, q.Boasts[b]); }
    Want("c2 init; c2 state 5; c1 init; players; hero; blocking?; open; cancel; players; mode 32 0; "); SAID; CHECK(((char*)self)[0x18] == 1 && ((char*)self)[0x2a] == 1 && g_refs == 0); long* comps = (long*)self[7]; CHECK(self[8] - self[7] == 8 && comps[0] == (long)g_comp && comps[1] == (long)(g_comp + 1));
    // the boasts of a group, with the entries c5, c15 and c20; only while the quest has more than one boast
    CHECK(self[4] == 3 && g_live == 3 && g_wide == 6); long* first = (long*)map[2]; long* last = (long*)map[3]; CHECK(first[4] == (long)(g_comp + 4) && first[5] == 11 && last[4] == (long)(g_comp + 19) && last[5] == 14 && last[12] == 8 && first[6] == 100 && !strcmp((char*)last[8], "SE") && first[8] != last[8]);
    // open already: the groups go, nothing else is made
    (Dirty(), s)->Activate(); Want("quick off; quick update 1; "); SAID; CHECK(self[4] == 0 && g_live == 0 && g_wide == 0 && map[1] == 0 && map[2] == (long)map && map[3] == (long)map);
    ((char*)self)[0x18] = 0; g_next = 0; g_blocking = false; hero[12] = 0; node[4][0] = (long)node[0]; node[0][0] = (long)node[4]; (Dirty(), s)->Activate(); CHECK(strstr(g_log, "hero; blocking?; players; mode 32 0; ") != 0 && strstr(g_log, "c2 offsets 1; ") != 0 && self[4] == 0); g_log[0] = 0; g_len = 0; ((char*)self)[0x18] = 0; g_next = 0; g_hero = 0; (Dirty(), s)->Activate(); CHECK(strstr(g_log, "players; hero; players; mode 32 0; ") != 0 && self[8] - self[7] == 24 && Both((SComp**)self[7], 6) && g_live == 0 && g_wide == 0 && g_refs == 0);
    // a fourth time: now there is room for both
    g_log[0] = 0; g_len = 0; ((char*)self)[0x18] = 0; g_next = 0; (Dirty(), s)->Activate(); CHECK(self[8] - self[7] == 32 && self[9] == self[8] && Both((SComp**)self[7], 8));
    if (g_bad) { printf("0056ad40 FAIL\n"); return 1; }
    printf("0056ad40_TEST PASS\n");
    return 0;
}
