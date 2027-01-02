// Behaviour test for 0x008D23C0 CGameScriptThing::MsgIsPresentedWithItem(CCharString& itemDefName) const, run on the object of the row.
// A thing that exists and is not dead and has the component CTCEntityEvents (0x42): the first event of the script's last interval, later than LastScriptFrame and not
// later than CurrentScriptFrame, of type 10 or 11 gives the name of the presented item's definition and true. Without a running quest or its script both frames are 0.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { std::printf("line %d: %s\n", __LINE__, #c); g_bad = 1; } } while (0)

static int g_strings = 0;                                                     // the live strings of GetString
class CCharString { public: char* PStringData; CCharString(char* p) : PStringData(p) { } CCharString(const CCharString&); ~CCharString(); const CCharString& operator=(const CCharString& other); };
CCharString::~CCharString() { if (PStringData) { std::free(PStringData); --g_strings; PStringData = 0; } }
CCharString::CCharString(const CCharString& o) : PStringData(0) { if (o.PStringData) { PStringData = (char*)std::malloc(32); std::strcpy(PStringData, o.PStringData); ++g_strings; } }
static char g_name[64]; static CCharString* g_target = 0;
const CCharString& CCharString::operator=(const CCharString& other) { g_target = this; std::strcpy(g_name, other.PStringData); return *this; }

class CDefString { public: long m_index; CDefString(const CDefString& o) : m_index(o.m_index) { } CDefString(long i) : m_index(i) { } };
class CDefStringTable { public: int Id; CCharString GetString(long index) const; };
extern CDefStringTable GDefStringTable; CDefStringTable GDefStringTable = { 0x77 };
CCharString CDefStringTable::GetString(long index) const
{
    CHECK(Id == 0x77);
    char* p = (char*)std::malloc(32); std::sprintf(p, "DEF_%ld", index); ++g_strings; return CCharString(p);
}

enum ETCInterfaceType { };
class CTCBase;
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> Entry;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    Entry* Start; Entry* Finish; const Entry* LowerBound(const ETCInterfaceType& key) const; };
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > Map;
const Entry* Map::LowerBound(const ETCInterfaceType& key) const { const Entry* e = Start; while (e != Finish && (int)e->first < (int)key) ++e; return e; }

struct Thing { int Bytes0[8]; unsigned int Using[9]; Map Components; char More[0x45]; unsigned char Life; char Rest[6]; long Def; };
class CThing { public: CDefString GetDefName() const; };
CDefString CThing::GetDefName() const { return CDefString(((const Thing*)this)->Def); }

class CBaseObject;
class CBaseIntelligentPointer { public: void* VTable; CBaseObject* Item; CBaseObject* GetPItem() const; };
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }

struct Script { char Containers[0x2C]; struct Thread* PActiveThread; };
struct Thread { char Before[0x18]; long Last, Current; };
struct Quest { char State[8]; Script* PScript; };
class CCPPointerInfo;
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; };
class CQuestManager { public: char State[0x88]; Quest* PQuestCurrentlyRunning; };
template <class T> class CTBaseSingletonNoDefaultAlloc { static CCountedPointer<T> PClass; public: static void Set(T* p) { PClass.Data = p; } };
template <class T> CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass = { 0, 0 };

static int g_types = 0;                                                       // calls of GetType
struct Event { virtual int First() const { return 10; } virtual int GetType() const { ++g_types; return Type; } virtual int Wrong() const { return 10; }
    long WorldFrame; CBaseIntelligentPointer By, Item; int Type; };
struct Node { Node* Next; Node* Previous; Event* Data; void* Info; };
struct Events { char Before[0xC]; Node* Head; };

class CScriptThing { public: virtual ~CScriptThing() { } void* PImp[2]; };
class CGameScriptThing : public CScriptThing { public:
    CBaseIntelligentPointer PThing;                                           // +0x0C
    virtual bool MsgIsPresentedWithItem(CCharString& itemDefName) const; };

static CGameScriptThing g_thing; static Thing g_subject, g_apple, g_sword, g_giver; static Events g_tc, g_other; static Node g_head; static std::vector<Node*> g_nodes;
static void Clear() { for (size_t i = 0; i < g_nodes.size(); ++i) { delete g_nodes[i]->Data; delete g_nodes[i]; } g_nodes.clear(); g_head.Next = g_head.Previous = &g_head; }
static void Add(long frame, int type, Thing* item)
{
    Node* n = new Node; Event* e = (Event*)new Event; e->WorldFrame = frame; e->Type = type; e->By.Item = (CBaseObject*)&g_giver; e->Item.Item = (CBaseObject*)item;
    n->Data = e; n->Info = 0; n->Next = &g_head; n->Previous = g_head.Previous; g_head.Previous->Next = n; g_head.Previous = n; g_nodes.push_back(n);
}
static CCharString g_out(0);
static bool Ask() { g_name[0] = 0; g_target = 0; g_types = 0; bool r = g_thing.CGameScriptThing::MsgIsPresentedWithItem(g_out); CHECK(g_strings == 0); CHECK(r == (g_target == &g_out)); return r; }
static bool Is(const char* s) { return std::strcmp(g_name, s) == 0; }
#pragma warning(disable: 4311 4312)

int main()
{
    CHECK((char*)&g_subject.Components - (char*)&g_subject == 0x44 && (char*)&g_subject.Life - (char*)&g_subject == 0x91 && (char*)&g_thing.PThing - (char*)&g_thing == 0xC);
    static CQuestManager manager; static Quest quest; static Script script; static Thread thread;
    CTBaseSingletonNoDefaultAlloc<CQuestManager>::Set(&manager);
    manager.PQuestCurrentlyRunning = &quest; quest.PScript = &script; script.PActiveThread = &thread; thread.Last = 10; thread.Current = 20;
    g_apple.Def = 2; g_sword.Def = 1; g_giver.Def = 9; g_subject.Def = 8;
    Entry list[4]; list[0].first = (ETCInterfaceType)5; list[0].second = (CTCBase*)&g_other; list[1].first = (ETCInterfaceType)0x42; list[1].second = (CTCBase*)&g_tc;
    list[2].first = (ETCInterfaceType)0x50; list[2].second = (CTCBase*)&g_other; list[3].first = (ETCInterfaceType)0x51; list[3].second = (CTCBase*)&g_other;
    g_subject.Components.Start = list; g_subject.Components.Finish = list + 3; g_subject.Using[2] = 4; g_tc.Head = &g_head; g_other.Head = 0; g_thing.PThing.Item = (CBaseObject*)&g_subject;

    Clear(); CHECK(!Ask() && g_types == 0);                                   // no event
    Add(10, 10, &g_apple); CHECK(!Ask() && g_types == 0);                     // not later than the last frame
    Add(21, 10, &g_apple); CHECK(!Ask() && g_types == 0);                     // later than the current frame
    Add(15, 9, &g_apple); Add(15, 12, &g_apple); Add(15, 0, &g_apple); CHECK(!Ask() && g_types == 3);   // other types
    Add(20, 10, &g_sword); CHECK(Ask() && Is("DEF_1") && g_types == 4);       // the current frame itself counts
    Add(16, 11, &g_apple); CHECK(Ask() && Is("DEF_1"));                       // the first one wins
    Clear(); Add(11, 11, &g_apple); Add(12, 10, &g_sword); CHECK(Ask() && Is("DEF_2") && g_types == 1);   // type 11
    g_subject.Life = 1; CHECK(!Ask()); g_subject.Life = 0xFE; CHECK(Ask() && Is("DEF_2")); g_subject.Life = 0;   // dead: bit 0 alone
    g_subject.Using[2] = 0xFFFFFFFB; CHECK(!Ask()); g_subject.Using[2] = 4;   // without the component
    g_thing.PThing.Item = 0; CHECK(!Ask()); g_thing.PThing.Item = (CBaseObject*)&g_subject;               // no thing
    manager.PQuestCurrentlyRunning = 0; CHECK(!Ask()); manager.PQuestCurrentlyRunning = &quest;           // no quest: both frames are 0
    quest.PScript = 0; CHECK(!Ask());                                         // no script
    Clear(); Add(0, 10, &g_apple); CHECK(!Ask()); Add(-1, 10, &g_apple); Add(1, 10, &g_apple); CHECK(!Ask());
    quest.PScript = &script; manager.PQuestCurrentlyRunning = 0; CHECK(!Ask()); manager.PQuestCurrentlyRunning = &quest;
    thread.Last = -5; thread.Current = -1; CHECK(Ask() && Is("DEF_2"));       // signed frames
    thread.Last = -2; thread.Current = -2; CHECK(!Ask());
    // the component flag without an entry for 0x42: Fable.exe takes the entry behind the map's last one, not the one that LowerBound gives
    thread.Last = -5; thread.Current = -1; list[1].first = (ETCInterfaceType)0x43; list[1].second = (CTCBase*)&g_other; list[2].second = (CTCBase*)&g_tc; g_subject.Components.Finish = list + 2;
    static Node none; none.Next = none.Previous = &none; g_other.Head = &none; CHECK(Ask() && Is("DEF_2"));
    Clear();
    if (g_bad) { std::printf("008d23c0_TEST FAIL\n"); return 1; }
    std::printf("008d23c0_TEST PASS\n");
    return 0;
}
