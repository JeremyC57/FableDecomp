import sys,os,struct; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
T0=[struct.unpack('<I',rd(0x1238C8C+4*i,4))[0] for i in range(79)]; N=[]
for i,a in enumerate(T0):
    n=sorted(x for x in BY.get('%08x'%a,[]) if '@CScriptThing@@' in x); 
    if i and len(n)!=1: print(i,'%08x'%a,n)
    N.append(n[0] if n else '-')
o=Ob('w/SL1/o/0089a510.obj'); H=open(W+'rebuild/include/engine/CScriptThing.h').read(); import re
hd=dict((int(i),(x.split('(')[0].split()[-1].strip('&*'),y.lower())) for x,i,y in re.findall(r'virtual ([^;{]+);[^\n]*?//\s+(\d+) 0x([0-9A-Fa-f]{8})',H))
bad=[i for i in range(1,79) if i not in hd or hd[i][1]!='%08x'%T0[i] or '?'+hd[i][0]+'@' not in N[i]]; print('header v. table',bad)
pickle.dump((T0,N),open('w/SL1/slots.pkl','wb')) if 'pickle' in globals() else open('w/SL1/slots.txt','w').write('\n'.join('%d %08x %s'%(i,a,n) for i,(a,n) in enumerate(zip(T0,N))))
for a,fn,slot,arg,what in (('0089a510','GetNearestWithScriptName',75,'scriptName','ScriptName'),('0089a880','GetNearestWithDefName',80,'defName','DefName')):
    D=a=='0089a880'
    t='''// Behaviour test for 0x%s CGameScriptInterface::%s(const CScriptThing& from, const CCharString& %s) const, run on the object of the row.
// Of the things with the %s name (slot %d of the interface fills a list) the one nearest to `from` in X and Y, without `from` itself%s;
// %s; an empty thing when there is none. The best squared distance is kept as a whole number.
// Every copied thing gives its reference back, the list's storage is freed, and the result counts as one more reference.
// The class table of CScriptThing in the object (0x01238C8C in Fable.exe, 79 slots) is read slot by slot: the names below are the landed names of the 78 addresses
// that Fable.exe has in slots 1 to 78.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { printf("line %%d: %%s\\n", __LINE__, #c); g_bad = 1; } } while (0)

static int g_deletes = 0; static void* g_deleted[16];
void __cdecl operator delete(void* p) { if (g_deletes < 16) g_deleted[g_deletes] = p; ++g_deletes; }

static void* g_storage = 0; static int g_frees = 0;                           // the list's storage, and how often it is freed
extern "C" void __cdecl free(void* p) { if (p && p == g_storage) ++g_frees; }

class C3DVector { public: float X, Y, Z; };
class CCharString { public: void* PStringData; };
class CBaseClass { public: CBaseClass(); virtual ~CBaseClass(); };
static int g_bases = 0;                                                       // the live objects that the row has made
CBaseClass::CBaseClass() { ++g_bases; }
CBaseClass::~CBaseClass() { --g_bases; }
class CCPPointerInfo { public: long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; };
class CScriptThing : public CBaseClass { public:
    virtual ~CScriptThing();                                                  // in the object of the row
    CCountedPointer<CScriptThing> PImp;
protected: static C3DVector NullCoord;
public: static void SetNull(float x, float y) { NullCoord.X = x; NullCoord.Y = y; NullCoord.Z = 9; }
};
C3DVector CScriptThing::NullCoord;

// the other slots of the table: each name leads to a function of its own
static int g_traps = 0;
#define T(n) extern "C" void __cdecl Slot##n() { g_traps += 1##n; }
%s
#undef T
%s
typedef void (__cdecl* Slot)();
static const Slot g_slots[79] = { 0, %s };

// things as Fable.exe sees them through their tables: slot 0 destroys, slot 6 GetPos, slot 78 IsEqualTo
struct Imp { void** Table; void* PImp; void* Info; C3DVector Pos; int Id; };
static int g_equal = 0;
static const C3DVector* __fastcall ImpGetPos(Imp* p) { return &p->Pos; }
static bool __fastcall ImpIsEqualTo(Imp* p, int, const Imp* other) { ++g_equal; return p == other; }
static void* g_table[79];
static void Wrong() { printf("a wrong slot was called\\n"); exit(1); }
static int g_released = 0; static void* g_releasedData = 0;
static void __fastcall Release(void* data) { ++g_released; g_releasedData = data; }

// the list: an array that malloc gave, as the row frees it
template <class T> struct Plain { T* First; T* Last; T* End; };
namespace std { template <class T> class allocator; template <class T, class A = allocator<T> > class vector { public: T* First; T* Last; T* End; }; }
static Imp* g_imp[8]; static CCPPointerInfo g_info[8]; static int g_count = 0, g_room = 0; static const CCharString* g_name = 0;
static void** g_thingTable = 0; static int g_things = 0, g_destroyed = 0;
// slot 0 of the things in the list
static void* __fastcall DestroyThing(CScriptThing* p, int, unsigned int flags) { CHECK(flags == 0); ++g_destroyed; if (p->PImp.Info) --p->PImp.Info->RefCount; return p; }
#define S(n) virtual void v##n() const { Wrong(); }
#define S10(n) S(n##0) S(n##1) S(n##2) S(n##3) S(n##4) S(n##5) S(n##6) S(n##7) S(n##8) S(n##9)
class CGameScriptInterface { public:
    S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9) S10(1) S10(2) S10(3) S10(4) S10(5) S10(6)
%s
    S(81)
    virtual CScriptThing %s(const CScriptThing& from, const CCharString& %s) const;
};
const CGameScriptInterface* g_self = 0;
long CGameScriptInterface::GetAllThingsWith%s(const CCharString& name, std::vector<CScriptThing>& list) const
{
    CHECK(list.First == 0 && list.Last == 0 && list.End == 0);
    g_name = &name; g_self = this; g_storage = 0; g_frees = 0;
    if (!g_count && !g_room) return 0;
    CScriptThing* p = (CScriptThing*)malloc(sizeof(CScriptThing) * (g_count + 2)); g_storage = p;
    for (int i = 0; i < g_count; ++i) { *(void***)&p[i] = g_thingTable; p[i].PImp.Data = (CScriptThing*)g_imp[i]; p[i].PImp.Info = g_imp[i] ? &g_info[i] : 0; }
    list.First = p; list.Last = p + g_count; list.End = p + g_count + 2;
    return g_count;
}

static Imp g_from, g_store[8];
static Imp* Set(int i, float x, float y, float z) { Imp* p = &g_store[i]; p->Table = g_table; p->Pos.X = x; p->Pos.Y = y; p->Pos.Z = z; p->Id = i; g_imp[i] = p; return p; }

// runs the row and looks at everything around it; the answer is the place of the nearest thing, -1 for the empty thing
static int Ask(int count, long references = 5)
{
    static CGameScriptInterface gsi; static CCharString name; int i, answer = -1;
    struct { void** Table; void* Data; void* Info; } from = { 0, 0, 0 };
    static void* fromTable[79]; for (i = 0; i < 79; ++i) fromTable[i] = (void*)Wrong;
    struct FromPos { static const C3DVector* __fastcall Get(void*) { return &g_from.Pos; } }; fromTable[6] = (void*)FromPos::Get;
    from.Table = fromTable; from.Data = &g_from; g_from.Table = g_table;
    g_count = count; g_bases = 0; g_deletes = 0; g_released = 0; g_destroyed = 0; g_equal = 0;
    for (i = 0; i < 8; ++i) { g_info[i].RefCount = references; g_info[i].DeleteFunc = Release; g_info[i].Data = g_imp[i]; }
    union { char Bytes[sizeof(CScriptThing)]; void* Align; } room; CScriptThing* r = (CScriptThing*)room.Bytes; memset(room.Bytes, 0xCC, sizeof room.Bytes);
    new (r) CScriptThing(gsi.CGameScriptInterface::%s(*(CScriptThing*)&from, name));
    CHECK(g_self == &gsi && g_name == &name); CHECK(g_frees == (g_storage ? 1 : 0)); CHECK(g_destroyed == count);
    if (r->PImp.Data) { for (i = 0; i < count; ++i) if (r->PImp.Data == (CScriptThing*)g_imp[i]) answer = i; CHECK(answer >= 0 && r->PImp.Info == &g_info[answer]); }
    else CHECK(r->PImp.Info == 0);
    void** t = *(void***)r;                                                   // the class table in the object of the row
    CHECK(t[0] != 0); for (i = 1; i < 79; ++i) if (i != 6) CHECK(t[i] == (void*)g_slots[i]);
    CHECK(((const C3DVector* (__fastcall*)(void*))t[6])(r) == (answer >= 0 ? &g_imp[answer]->Pos : (const C3DVector*)&g_null()));
    CHECK(g_traps == 0); CHECK(g_bases == (count ? -count : 1));                // every copy is destroyed to the end
    return answer;
}
'''
    # kept simple: placeholders filled below
    t=t.replace('static Imp g_from,','struct NullOf : CScriptThing { static C3DVector& Get() { return NullCoord; } };\nstatic C3DVector& g_null() { return NullOf::Get(); }\nstatic Imp g_from,')
    fill='    S(70) S(71) S(72) S(73) S(74)\n    virtual long GetAllThingsWithScriptName(const CCharString& name, std::vector<CScriptThing>& list) const;    // slot 75\n    S(76) S(77) S(78) S(79) S(80)' if not D else '    S10(7)\n    virtual long GetAllThingsWithDefName(const CCharString& name, std::vector<CScriptThing>& list) const;       // slot 80'
    al='\n'.join('#pragma comment(linker, "/alternatename:%s=_Slot%02d")'%(N[i],i) for i in range(1,79) if i!=6)
    t=t%(a.upper(),fn,arg,'script' if not D else 'definition',slot,'' if not D else ', and only when there is more than one',
      'the first of the list when no other thing counts' , '\n'.join(' '.join('T(%02d)'%i for i in range(j,min(j+10,79)) if i not in(0,6)) for j in range(0,79,10)), al, ', '.join('0' if i==6 else 'Slot%02d'%i for i in range(1,79)), fill, fn, arg, what, fn)
    t+='''
int main()
{
    int i; for (i = 0; i < 79; ++i) g_table[i] = (void*)Wrong;
    g_table[6] = (void*)ImpGetPos; g_table[78] = (void*)ImpIsEqualTo;
    static void* things[79]; for (i = 0; i < 79; ++i) things[i] = (void*)Wrong; things[0] = (void*)DestroyThing; g_thingTable = things;
    CScriptThing::SetNull(100, 0);
'''
    if not D: t+='''
    CHECK(Ask(0) == -1); CHECK(g_storage == 0);                               // nothing with the name
    g_room = 1; CHECK(Ask(0) == -1); CHECK(g_storage != 0); g_room = 0;       // the same with an empty list that has storage
    g_from.Pos.X = 1; g_from.Pos.Y = 2; g_from.Pos.Z = 3;
    g_imp[0] = &g_from; CHECK(Ask(1) == 0 && g_equal == 1);                   // only `from` itself: the first of the list
    Set(0, 50, 2, 3); CHECK(Ask(1) == 0);
    Set(0, 11, 2, 3); g_imp[1] = &g_from; Set(2, 4, 6, 900); Set(3, -1, 0, 3); CHECK(Ask(4) == 3 && g_equal == 4);   // 100, itself, 25 (Z does not count), 8
    CHECK(g_info[3].RefCount == 5 && g_info[0].RefCount == 4 && g_info[2].RefCount == 4);                           // the list gave one back, the result holds one
    Set(3, 4, 6.4f, 0); CHECK(Ask(4) == 2);                                   // 28.36 is farther than 25
    Set(0, 6, 2.5f, 0); Set(1, 6, 2.2f, 0); CHECK(Ask(2) == 0);               // 25.25 is kept as 25, and 25.04 is not less
    Set(1, 6, 2, 0); CHECK(Ask(2) == 0); Set(1, 5.9f, 2, 0); CHECK(Ask(2) == 1);   // equal is not nearer
    Set(0, 1000, 2, 0); Set(1, 900, 2, 0); Set(2, 950, 2, 0); CHECK(Ask(3) == 1);  // no upper end: -1 stands for none yet
    Set(0, 1, 2, 0); Set(1, 1, 2, 0); CHECK(Ask(2) == 0);                     // distance 0 is a distance
'''
    else: t+='''
    CHECK(Ask(0) == -1); CHECK(g_storage == 0);                               // nothing with the name
    g_room = 1; CHECK(Ask(0) == -1); CHECK(g_storage != 0); g_room = 0;       // the same with an empty list that has storage
    g_from.Pos.X = 1; g_from.Pos.Y = 2; g_from.Pos.Z = 3;
    g_imp[0] = &g_from; CHECK(Ask(1) == 0 && g_equal == 1);                   // only `from` itself: the first of the list
    Set(0, 11, 2, 3); g_imp[1] = &g_from; Set(2, 4, 6, 900); Set(3, -1, 0, 3); CHECK(Ask(4) == 3);   // 100, itself, 25 (Z does not count), 8
    CHECK(g_info[3].RefCount == 5 && g_info[0].RefCount == 4 && g_info[2].RefCount == 4);           // the list gave one back, the result holds one
    Set(3, 4, 6.4f, 0); CHECK(Ask(4) == 2);                                   // 28.36 is farther than 25
    Set(0, 6, 2.5f, 0); Set(1, 6, 2.2f, 0); CHECK(Ask(2) == 0);               // 25.25 is kept as 25, and 25.04 is not less
    Set(1, 6, 2, 0); CHECK(Ask(2) == 0); Set(1, 5.9f, 2, 0); CHECK(Ask(2) == 1);   // equal is not nearer
    Set(0, 1000, 2, 0); Set(1, 900, 2, 0); CHECK(Ask(2) == 0 && g_equal == 0);     // 100000 is the upper end
    Set(1, 301, 102, 0); CHECK(Ask(2) == 0);                                  // 300 * 300 + 100 * 100 is not below it
    Set(1, 900, 2, 0); Set(2, 317, 2, 0); CHECK(Ask(3) == 2);                                    // 316 * 316 = 99856 is below it
    Set(2, 318, 2, 0); CHECK(Ask(3) == 0);                                    // 317 * 317 = 100489 is not
    Set(0, 1, 2, 0); Set(1, 1, 2, 0); CHECK(Ask(2) == 0);                     // distance 0 is a distance
    Set(0, 200, 2, 0); g_imp[1] = 0; CHECK(Ask(2) == 0);                      // an empty thing stands at NullCoord (100, 0), here behind the first ...
'''.replace('''    Set(0, 200, 2, 0); g_imp[1] = 0; CHECK(Ask(2) == 0);                      // an empty thing stands at NullCoord (100, 0), here behind the first ...
''','''    CScriptThing::SetNull(1000, 0); Set(0, 200, 2, 0); g_imp[1] = 0; Set(2, 190, 2, 0); CHECK(Ask(3) == 2);   // an empty thing stands at NullCoord
''')
    t+='''    // the last reference of a thing: the object is released, its count deleted
    Set(0, 50, 2, 0); Set(1, 3, 2, 0); CHECK(Ask(2, 0) == 1); CHECK(g_released == 2 && g_deletes == 2); CHECK(g_releasedData == g_imp[1]);
    for (i = 0; i < g_deletes; ++i) CHECK(g_deleted[i] == &g_info[0] || g_deleted[i] == &g_info[1]);
    if (g_bad) { printf("%s_TEST FAIL\\n"); return 1; }
    printf("%s_TEST PASS\\n");
    return 0;
}
'''%(a,a)
    open('w/SL1/ts/%s.cpp'%a,'w').write(t)
