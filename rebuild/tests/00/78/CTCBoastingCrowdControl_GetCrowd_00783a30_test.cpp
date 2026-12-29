// Behaviour test for 0x00783A30 CTCBoastingCrowdControl::GetCrowd, linked with the row's object (the test only declares the function and defines what it calls):
// a live crowd of the hero is handed back with its component; a dead or lost one is taken out of HeroCrowdThings; when asked for, a new crowd is made at the
// podium, gets the component and the hero, and goes into the map under the hero's identifier.
#include <stdio.h>
#include <string.h>
class C3DVector; class CBaseObject; class CTCBase; class CTCParamsBase; class CThing; class CTCCreatureGroupBoastingCrowd;
template <class T> class CIntelligentPointer { long Data[2]; };           // only its size counts here
namespace std {
struct _Rb_tree_node_base { long _M_color; _Rb_tree_node_base* _M_parent; _Rb_tree_node_base* _M_left; _Rb_tree_node_base* _M_right; };
template <class _Dummy> struct _Rb_global {
    static _Rb_tree_node_base* __cdecl _Rebalance_for_erase(_Rb_tree_node_base* z, _Rb_tree_node_base*& root, _Rb_tree_node_base*& leftmost, _Rb_tree_node_base*& rightmost);
};
template <class T> struct less;
template <class T> class allocator;
template <class A, class B> struct pair { A first; B second; pair() { } };
template <class P> struct _Select1st;
template <class T> struct _Nonconst_traits;
template <class V, class Traits> struct _Rb_tree_iterator { _Rb_tree_node_base* _M_node; };
template <class K, class V, class KeyOfValue, class Compare, class Alloc> class _Rb_tree {
public:
    pair<_Rb_tree_iterator<V, _Nonconst_traits<V> >, bool> insert_unique(const V& v);
};
}
typedef unsigned __int64 TUID;
typedef std::pair<const TUID, CIntelligentPointer<CThing> > TValue;
typedef std::_Rb_tree<TUID, TValue, std::_Select1st<TValue>, std::less<TUID>, std::allocator<TValue> > TTree;
typedef std::pair<std::_Rb_tree_iterator<TValue, std::_Nonconst_traits<TValue> >, bool> TInserted;

static char g_log[64]; static int g_n = 0;                              // the calls in their order
static void Log(char what) { if (g_n < 63) { g_log[g_n++] = what; g_log[g_n] = 0; } }

class CCharString { public: const char* Text; CCharString(const char* text, long length); ~CCharString(); };
CCharString::CCharString(const char* text, long length) : Text(length == -1 ? text : "wrong length") { Log('S'); }
CCharString::~CCharString() { Log('s'); }
class CWorld { public: long Data[8]; };                                 // the definition manager's pointer stands at +0x10
static CWorld g_world; static const void* g_worldOf = 0;
class CTCBase { protected: const CWorld& PeekWorld() const; };
const CWorld& CTCBase::PeekWorld() const { Log('W'); g_worldOf = this; return g_world; }
static const void* g_defManager = 0; static char g_defName[64];
class CDefinitionManager { public: long GetDefGlobalIndexFromName(const CCharString& name) const; };
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const { Log('I'); g_defManager = this; strcpy(g_defName, name.Text); return 4711; }
class CThing { public: const C3DVector& GetPos() const; CTCBase* AddTC(const CCharString& name, bool flag, const CTCParamsBase* params); };
static long g_pos[3]; static const void* g_posOf = 0;
const C3DVector& CThing::GetPos() const { Log('O'); g_posOf = this; return *(const C3DVector*)g_pos; }
static long g_newThing[0x40]; static long g_newTC[4]; static long g_createDef = 0; static const void* g_createPos = 0;
class CTCDInternalMarker { public: static CThing* __fastcall Create(long def, const C3DVector& pos); };
CThing* __fastcall CTCDInternalMarker::Create(long def, const C3DVector& pos) { Log('C'); g_createDef = def; g_createPos = &pos; return (CThing*)g_newThing; }
static const void* g_addOf = 0; static char g_addName[64]; static bool g_addArgs = false;
CTCBase* CThing::AddTC(const CCharString& name, bool flag, const CTCParamsBase* params) { Log('A'); g_addOf = this; strcpy(g_addName, name.Text); g_addArgs = !flag && params == 0; return (CTCBase*)g_newTC; }
static const void* g_heroOf = 0; static const void* g_hero = 0;
class CTCCreatureGroupBoastingCrowd { public: void SetHero(CThing& hero); };
void CTCCreatureGroupBoastingCrowd::SetHero(CThing& hero) { Log('H'); g_heroOf = this; g_hero = &hero; }

static CBaseObject* g_item = 0; static const void* g_itemOf = 0; static const void* g_setOf = 0; static const void* g_set = 0; static const void* g_dtorOf = 0;
class __declspec(novtable) CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const; void SetPItem(CBaseObject* item);
};
CBaseIntelligentPointer::CBaseIntelligentPointer() { Log('B'); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log('D'); g_dtorOf = this; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { Log('G'); g_itemOf = this; return g_item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Log('P'); g_setOf = this; g_set = item; }

static const void* g_insertInto = 0; static const void* g_insertValue = 0; static TUID g_insertKey = 0;
template <> TInserted TTree::insert_unique(const TValue& v) { Log('U'); g_insertInto = this; g_insertValue = &v; g_insertKey = *(const TUID*)&v; TInserted r; r.first._M_node = 0; r.second = true; return r; }
static const void* g_erased = 0; static std::_Rb_tree_node_base* g_unlinked = 0;
template <> std::_Rb_tree_node_base* std::_Rb_global<bool>::_Rebalance_for_erase(std::_Rb_tree_node_base* z, std::_Rb_tree_node_base*&, std::_Rb_tree_node_base*&, std::_Rb_tree_node_base*&)
{ Log('R'); g_erased = z; return g_unlinked = z; }
static bool g_watch = false; static const void* g_freed = 0;
extern "C" void __cdecl free(void* p) { if (g_watch) { Log('F'); g_freed = p; } }   // nothing is released

struct SNode { std::_Rb_tree_node_base Base; TUID Key; void* Value[2]; };           // key +0x10, pointer +0x18
struct STree { std::_Rb_tree_node_base* Header; unsigned long Count; long Compare; };
struct Test;
class CTCBoastingCrowdControl {
    friend struct Test;
    long VTable; void* ParentThing; long Base[1]; bool Active; STree HeroCrowdThings; bool CrowdSizesSuppressed;   // +0, +4, +8, +0x0C, +0x10, +0x1C
    bool GetCrowd(CThing& hero, CThing** thing, CTCCreatureGroupBoastingCrowd** component, bool create);
};
static int Fail(int line) { printf("FAIL line %d log %s\n", line, g_log); return 1; }
struct Entry { long Type; void* Component; };
struct Test {
    static SNode header, n[3]; static CTCBoastingCrowdControl control; static long hero[0x40], parent[4], thing[0x40], old[4], other[4]; static CThing* outThing; static CTCCreatureGroupBoastingCrowd* outTC;
    static void Start(TUID uid)                                         // three crowds; n[0] is the root
    {
        static const TUID key[3] = { ((TUID)2 << 32) + 3, ((TUID)1 << 32) + 9, ((TUID)2 << 32) + 9 };
        memset(&header, 0, sizeof header); memset(n, 0, sizeof n); memset(&control, 0, sizeof control); memset(thing, 0, sizeof thing);
        for (int i = 0; i < 3; ++i) { n[i].Key = key[i]; n[i].Base._M_parent = i ? &n[0].Base : &header.Base; }
        n[0].Base._M_left = &n[1].Base; n[0].Base._M_right = &n[2].Base;
        header.Base._M_parent = &n[0].Base; header.Base._M_left = &n[1].Base; header.Base._M_right = &n[2].Base;
        control.ParentThing = parent; control.HeroCrowdThings.Header = &header.Base; control.HeroCrowdThings.Count = 3;
        *(TUID*)((char*)hero + 0x18) = uid; g_world.Data[4] = (long)&g_world.Data[6];
        outThing = (CThing*)other; outTC = (CTCCreatureGroupBoastingCrowd*)other; g_n = 0; g_log[0] = 0; g_item = 0;
        g_worldOf = g_defManager = g_posOf = g_createPos = g_addOf = g_heroOf = g_hero = g_itemOf = g_setOf = g_set = g_dtorOf = g_insertInto = g_insertValue = g_erased = g_freed = 0;
        g_defName[0] = g_addName[0] = 0; g_createDef = 0; g_insertKey = 0; g_addArgs = false;
    }
    static bool Call(bool create) { g_watch = true; bool r = control.GetCrowd(*(CThing*)hero, &outThing, &outTC, create); g_watch = false; return r; }
    static bool Made(TUID uid)                                          // what a new crowd needs, whatever stood in the map before
    {
        return g_worldOf == &control && g_defManager == &g_world.Data[6] && strcmp(g_defName, "INTERNAL_MARKER_LIGHT") == 0 && g_posOf == parent && g_createDef == 4711 && g_createPos == g_pos
            && g_addOf == g_newThing && strcmp(g_addName, "CTCCreatureGroupBoastingCrowd") == 0 && g_addArgs && g_heroOf == g_newTC && g_hero == hero
            && outThing == (CThing*)g_newThing && outTC == (CTCCreatureGroupBoastingCrowd*)g_newTC
            && g_insertInto == &control.HeroCrowdThings && g_insertKey == uid && g_set == g_newThing && g_setOf == (const char*)g_insertValue + 8;
    }
    static int Run()
    {
        const TUID last = ((TUID)2 << 32) + 9, none = ((TUID)2 << 32) + 4;
        Start(none);                                                    // no crowd, none wanted
        if (Call(false) || g_n != 0) return Fail(__LINE__);
        if (outThing != (CThing*)other || outTC != (CTCCreatureGroupBoastingCrowd*)other || control.HeroCrowdThings.Count != 3) return Fail(__LINE__);
        Start(none);                                                    // no crowd, one is made
        if (!Call(true) || strcmp(g_log, "SWIsOCSAsHBPUD") != 0) return Fail(__LINE__);
        if (!Made(none) || control.HeroCrowdThings.Count != 3) return Fail(__LINE__);

        Entry types[3] = { { 0x10, other }, { 0x74, old }, { 0x90, other } };
        Start(last);                                                    // a live crowd with the component
        g_item = (CBaseObject*)thing; ((unsigned char*)thing)[0x91] = 0xFE; thing[0x2C / 4] = 1 << 20; thing[0x44 / 4] = (long)types; thing[0x48 / 4] = (long)(types + 3);
        if (!Call(true) || strcmp(g_log, "G") != 0 || g_itemOf != (char*)&n[2] + 0x18) return Fail(__LINE__);
        if (outThing != (CThing*)thing || outTC != (CTCCreatureGroupBoastingCrowd*)old) return Fail(__LINE__);
        thing[0x2C / 4] = ~(1 << 20); outTC = (CTCCreatureGroupBoastingCrowd*)other; g_n = 0;                     // a live crowd without it
        if (!Call(true) || strcmp(g_log, "G") != 0 || outTC != (CTCCreatureGroupBoastingCrowd*)other) return Fail(__LINE__);

        Start(last);                                                    // the thing is lost: the entry goes, nothing is made
        if (Call(false) || strcmp(g_log, "GRDF") != 0) return Fail(__LINE__);
        if (g_erased != &n[2] || g_dtorOf != (char*)&n[2] + 0x18 || g_freed != &n[2] || control.HeroCrowdThings.Count != 2) return Fail(__LINE__);
        if (outThing != 0 || outTC != (CTCCreatureGroupBoastingCrowd*)other) return Fail(__LINE__);
        Start(((TUID)1 << 32) + 9);                                     // a dead one: the entry goes, a new crowd is made
        g_item = (CBaseObject*)thing; ((unsigned char*)thing)[0x91] = 1;
        if (!Call(true) || strcmp(g_log, "GRDFSWIsOCSAsHBPUD") != 0 || g_erased != &n[1] || g_freed != &n[1]) return Fail(__LINE__);
        if (!Made(((TUID)1 << 32) + 9) || control.HeroCrowdThings.Count != 2) return Fail(__LINE__);
        return 0;
    }
};
SNode Test::header, Test::n[3]; CTCBoastingCrowdControl Test::control; long Test::hero[0x40], Test::parent[4], Test::thing[0x40], Test::old[4], Test::other[4]; CThing* Test::outThing; CTCCreatureGroupBoastingCrowd* Test::outTC;
int main()
{
    if (Test::Run()) return 1;
    puts("00783a30_TEST PASS");
    return 0;
}
