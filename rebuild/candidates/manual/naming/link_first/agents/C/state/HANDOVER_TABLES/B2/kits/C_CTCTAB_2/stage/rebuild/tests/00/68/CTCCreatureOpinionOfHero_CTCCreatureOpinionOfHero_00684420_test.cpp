// Behaviour test for 0x00684420 CTCCreatureOpinionOfHero::CTCCreatureOpinionOfHero(CThing&). It links the row's own object and runs its constructor, its class table and its deleting destructor.
// Expected values from Fable.exe: the members that the constructor sets, at their offsets; whose function stands in slots 1 to 27 of the class table 0x0125BC3C
// (B = CTCBase, D = the class's own); the calls of the deleting destructor in slot 0. The callees are stand-ins that note who was called and for which offset.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
#include "fable_compiler.h"
#include <string.h>
class CCharString; class CPersistContext; enum ETCInterfaceType;
class CThing;
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
template <class T> struct CRetailList {             // STLport list: one sentinel-node pointer
    struct node { node* next; node* prev; T value; };
    node* head;
    FABLE_FORCEINLINE CRetailList() : head(0)
    {
        node* sentinel = (node*)malloc(sizeof(node));
        sentinel->next = sentinel;
        sentinel->prev = sentinel;
        head = sentinel;
    }
};
template <class T> FABLE_FORCEINLINE T* UninitializedFillZeroOr(T* first, unsigned int count, int byteValue)
{
    memset(first, byteValue, count * sizeof(T));
    return first + count;
}
template <class T> struct SAllocProxy {           // STLport _STLP_alloc_proxy<T*, T, allocator<T> >
    T* _M_data;
    SAllocProxy(T* data) : _M_data(data) {}
    T* allocate(unsigned int count) { return (T*)malloc(count * sizeof(T)); }
};
struct CRetailMaskVector {                          // the retail mask vectors: one byte per entry
    unsigned char* _M_start;
    unsigned char* _M_finish;
    SAllocProxy<unsigned char> _M_end_of_storage;
    FABLE_FORCEINLINE CRetailMaskVector(unsigned int count, bool value) : _M_start(0), _M_finish(0), _M_end_of_storage(0)
    {
        _M_start = _M_end_of_storage.allocate(count);
        _M_end_of_storage._M_data = _M_start + count;
        _M_finish = UninitializedFillZeroOr(_M_start, count, value);
    }
};
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_FORCEINLINE
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#include "engine/CArray.h"
namespace std {
template<> FABLE_FORCEINLINE float* allocator<float>::allocate(size_t n, const void*) { return n ? (float*)malloc(n * sizeof(float)) : 0; }
template<> FABLE_FORCEINLINE float* uninitialized_fill_n(float* first, size_t n, const float& x) { return fill_n(first, n, x); }
template<> inline _Vector_base<float, allocator<float> >::_Vector_base(size_t n, const allocator<float>& a)
    : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0)
{
    _M_start = _M_end_of_storage.allocate(n);
    _M_finish = _M_start;
    _M_end_of_storage._M_data = _M_start + n;
}
template<> inline vector<float, allocator<float> >::vector(size_type n, const float& x, const allocator<float>& a)
    : _Vector_base<float, allocator<float> >(n, a)
{
    _M_finish = uninitialized_fill_n(_M_start, n, x);
}
}
class COpinionSet { public:                                // Ego_r.pdb: one member, five opinion values
    CArray<float> OpinionValues;
    COpinionSet() : OpinionValues(5) { }
};
class COpinionTransientOffset { public: unsigned char _body[0x18]; };
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01238C6C
public:
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem(item); }
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
class COpinionOfHeroDef { public:
    unsigned char _pad[0x30];
    long          PersonalityIndex;                 // +0x30
    long          ReactionMaskIndex;                // +0x34
    long          DeedMaskIndex;                    // +0x38
};
template <class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) {}
    T* operator->() const { return Object; }
};
class COpinionPersonalityDef;
class CDefClassBase { public:
    template <class T1> bool GetSubDef(CDefPointer<T1 const>*) const;   // 0x00685C00
};
struct CThingDefView {
    unsigned char  _pad[0x70];
    CDefClassBase* PDef;                            // +0x70
};
class CTCCreatureOpinionOfHero : public CTCBase {
public:
    virtual ~CTCCreatureOpinionOfHero();   // the compiler's own in both PDBs; a call in the deleting destructor 0x006866D0, so its home 0x006866F0 is only declared here
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnInitialActivate();
    virtual void OnKill();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
 public:         // vtable 0x0125BC3C
    long                                 LastOpinionReactionFrame;      // +0x0c
    float                                NumberOfTimesHit;              // +0x10
    float                                ToleranceToBeingHitOverride;   // +0x14
    long                                 FrameToDecayNumberOfTimesHit;  // +0x18
    CDefPointer<COpinionOfHeroDef>       PDef;                          // +0x1c
    CDefPointer<COpinionPersonalityDef>  PPersonalityDef;               // +0x20
    CRetailMaskVector                    AttitudeMask;                  // +0x24
    CRetailMaskVector                    ReactionMask;                  // +0x30
    CRetailMaskVector                    DeedMask;                      // +0x3c
    COpinionSet                          RelativeOpinion;               // +0x48
    CRetailList<long>                    PendingDeeds;                  // +0x54
    long                                 LastFrameAppliedDeedEffect[92];   // +0x58
    CRetailList<long>                    KnownDeeds[92];                // +0x1c8
    CRetailList<COpinionTransientOffset> TransientOffsets;              // +0x338
    long                                 ForcedAttitude;                // +0x33c
    bool                                 InteractedFlag;                // +0x340
    bool                                 GreetedFlag;                   // +0x341
    bool                                 HeroOpinionEnemy;              // +0x342
    bool                                 InFindAGuardAndYellForHelp;    // +0x343
    CIntelligentPointer<CThing>             PUnknownThreatOpinionSource;   // +0x344
    long                                 FrameLastUpdatedUnknownThreat; // +0x34c
    CTCCreatureOpinionOfHero(CThing& parent);
    void SetPersonalityOverride(long index, bool apply);   // 0x00681E60
    void SetOpinionReactionMask(long index);                // 0x00681CD0
    void SetOpinionDeedMask(long index);                    // 0x006821E0
};
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_thing[0x100], g_blob[0x40];
static char* g_obj; static char g_log[1024];
static void Log(const char* what, const void* where)
{
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%slocal ", what);
}
static char g_ran[64]; static void Ran(char who) { size_t n = strlen(g_ran); if (n < 60) g_ran[n] = who; }
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
static bool Untouched(void* p, int from, int to) { for (int i = from; i < to; ++i) if (At<unsigned char>(p, i) != 0xAB) return false; return true; }
struct Node { Node* next; Node* prev; };
void operator delete(void* p) { if (p == g_obj) strcat(g_log, "delete "); free(p); }
// Every function of the base class, for the class table. Each notes that the base's own function ran.
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) { ToBeRemoved = false; IsInGlobalUpdateTCs = false; CHECK((void*)&thing == (void*)g_thing); Log("base+", this); }
CTCBase::~CTCBase() { Log("base-", this); }
void CTCBase::OnSerialise(CPersistContext&, bool) { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { Ran('B'); }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::InitialActivate() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
void CTCBase::FrameUpdate() { Ran('B'); }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { Ran('B'); }
void CTCBase::Copy(const CTCBase&) { Ran('B'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
bool CTCBase::Validate(CCharString&) const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { Ran('B'); }
CCharString::CCharString(const char*, long) { }
CCharString::~CCharString() { }
// Calls the table's functions 1 to 27 through the base class. OnSerialise is protected there: a derived class may name it.
struct Caller : public CTCBase {
    static void Serialise(CTCBase* p) { (p->*&Caller::OnSerialise)(*(CPersistContext*)g_blob, false); }
};
static void CallTable(CTCBase* p)
{
    Caller::Serialise(p); p->OnRemove(); p->ConstructFromParams(*(CTCParamsBase*)g_blob); p->OnCreate(); p->InitialActivate(); p->OnInitialActivate();
    p->RenderUpdate(0.0f); p->HasFrameUpdate(); p->FrameUpdate(); p->BulletTimeFrameUpdate();
    p->DrawPreparePrimitivesForRendering(*(CEnginePrimitivePrepareInfo*)g_blob); p->Copy(*p); p->OnDie(); p->OnKill(); p->OnLevelUnload(); p->OnSetInLimbo(false);
    p->Validate(*(CCharString*)g_blob); p->IsFreeForDeletion(); p->IsSerialiseCreatable(); p->IsSerialisableForHeroState(); p->GetInterfaceType(); p->GetClassTypeName();
    p->IsComponentSerialisable(); p->IsDriver(); p->IsCopyable(); p->GlobalUpdate(false); p->HandleMessage(*(NTCMessages::CMessageBase*)g_blob);
}
// The class's own virtual functions, as FableWin.pdb declares them.
ETCInterfaceType CTCCreatureOpinionOfHero::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
CCharString CTCCreatureOpinionOfHero::GetClassTypeName() const { Ran('D'); return CCharString("", 0); }
void CTCCreatureOpinionOfHero::FrameUpdate() { Ran('D'); }
bool CTCCreatureOpinionOfHero::HasFrameUpdate() const { Ran('D'); return false; }
void CTCCreatureOpinionOfHero::OnInitialActivate() { Ran('D'); }
void CTCCreatureOpinionOfHero::OnKill() { Ran('D'); }
void CTCCreatureOpinionOfHero::OnSerialise(CPersistContext &, bool) { Ran('D'); }
bool CTCCreatureOpinionOfHero::IsComponentSerialisable() const { Ran('D'); return false; }
// Callees.
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { Log("ptr+", this); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log("ptr-", this); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = (CBaseObjectPointer*)item; Log(item == 0 ? "null" : "item", this); }
static unsigned char g_opinionDef[0x40];
template<> bool CDefClassBase::GetSubDef<COpinionOfHeroDef>(CDefPointer<const COpinionOfHeroDef>* out) const
{
    CHECK((void*)this == (void*)g_blob && *(void**)out == 0); Log("opinion", out); *(void**)out = g_opinionDef; return true;
}
void CTCCreatureOpinionOfHero::SetPersonalityOverride(long index, bool apply) { CHECK((void*)this == (void*)g_obj); sprintf(g_log + strlen(g_log), "personality%ld=%d ", index, apply); }
void CTCCreatureOpinionOfHero::SetOpinionReactionMask(long index) { CHECK((void*)this == (void*)g_obj); sprintf(g_log + strlen(g_log), "reaction%ld ", index); }
void CTCCreatureOpinionOfHero::SetOpinionDeedMask(long index) { CHECK((void*)this == (void*)g_obj); sprintf(g_log + strlen(g_log), "deed%ld ", index); }
static bool Filled(void* p, int offset, unsigned count, unsigned char value)          // start, finish and end of a buffer of count bytes, all of them value
{
    unsigned char* start = At<unsigned char*>(p, offset);
    if (start == 0 || _msize(start) != count || At<unsigned char*>(p, offset + 4) != start + count || At<unsigned char*>(p, offset + 8) != start + count) return false;
    for (unsigned i = 0; i < count; ++i) if (start[i] != value) return false;
    return true;
}
static bool OwnNode(void* p, int offset, unsigned size) { Node* n = At<Node*>(p, offset); return n != 0 && n->next == n && n->prev == n && _msize(n) == size; }
CTCCreatureOpinionOfHero::~CTCCreatureOpinionOfHero() { Log("own-", this); }
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    *(void**)(g_thing + 0x70) = g_blob; *(long*)(g_opinionDef + 0x30) = 3; *(long*)(g_opinionDef + 0x34) = 4; *(long*)(g_opinionDef + 0x38) = 5;
    void* p = malloc(0x350); memset(p, 0xAB, 0x350); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCBase* component = new (p) CTCCreatureOpinionOfHero(thing);
    CHECK((void*)component == p && strcmp(g_log, "base+0 ptr+344 null344 opinion1c personality3=1 reaction4 deed5 ") == 0);
    CHECK(At<void*>(p, 4) == (void*)g_thing);
    CHECK(At<long>(p, 0xc) == 0);
    CHECK(At<float>(p, 0x10) == 0);
    CHECK(At<float>(p, 0x14) == -1.0f);
    CHECK(At<long>(p, 0x18) == 0x7fffffff);
    CHECK(At<void*>(p, 0x1c) == (void*)g_opinionDef);
    CHECK(At<void*>(p, 0x20) == 0);
    CHECK(Filled(p, 0x24, 18, 1) && Filled(p, 0x30, 79, 1) && Filled(p, 0x3c, 92, 1) && Filled(p, 0x48, 5 * sizeof(float), 0));     // the three masks, the opinions
    CHECK(OwnNode(p, 0x54, 0xc) && OwnNode(p, 0x338, 0x20));
    { for (int i = 0; i < 92; ++i) if (At<long>(p, 0x58 + 4 * i) != -1 || !OwnNode(p, 0x1c8 + 4 * i, 0xc)) { ++g_fails; printf("deed %d\n", i); } }
    CHECK(At<long>(p, 0x33c) == 18);
    CHECK(At<bool>(p, 0x340) == 0);
    CHECK(At<bool>(p, 0x341) == 0);
    CHECK(At<bool>(p, 0x342) == 0);
    CHECK(At<bool>(p, 0x343) == 0);
    CHECK(At<long>(p, 0x34c) == 0);
    CallTable(component);
    CHECK(strcmp(g_ran, "DBBBBDBDDBBBBDBBBBBBDDDBBBB") == 0);
    g_log[0] = 0;
    delete component;
    CHECK(strcmp(g_log, "own-0 ptr-344 base-0 delete ") == 0);
    if (g_fails) { printf("log %s table %s\n", g_log, g_ran); return 1; }
    printf("00684420_TEST PASS\n");
    return 0;
}
