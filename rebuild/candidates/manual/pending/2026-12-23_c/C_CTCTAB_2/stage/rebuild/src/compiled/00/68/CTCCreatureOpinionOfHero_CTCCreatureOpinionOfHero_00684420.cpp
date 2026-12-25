// CTCCreatureOpinionOfHero::CTCCreatureOpinionOfHero(CThing* parent) -- opinion-of-hero thing component ctor: default counters, all-on attitude/reaction/deed masks, an empty opinion set, deed lists and the threat pointer, then the masks and personality applied from the owner's COpinionOfHeroDef and every deed's last-applied frame set to -1
// Leaf: ??0CTCCreatureOpinionOfHero@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCCreatureOpinionOfHero@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00684420, length 496 bytes (body 0x1ed + int3 padding), `ret 4`.
// Label correction: the catalog says CEngineSubPrimitive2DClockSprite::ctor, but the vtable stored, 0x0125BC3C, is
//   CTCCreatureOpinionOfHero (the ??_G at 0x006866D0 / dtor 0x006866F0 store the same vtable; labels_chunk190_195 corrections).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, malloc 0x00BFEA0E (STLport node/array allocator), CBaseIntelligentPointer
//   ctor 0x00A01B10 and SetPItem 0x00A01B90 (CIntelligentPointer<CThing> vtable 0x01238C6C), CDefClassBase::GetSubDef
//   <COpinionOfHeroDef> 0x00685C00 on the owner's def (+0x70), SetPersonalityOverride(long, bool) 0x00681E60,
//   SetOpinionReactionMask(long) 0x00681CD0, SetOpinionDeedMask(long) 0x006821E0.
// Layout: engine/CTCCreatureOpinionOfHero.h (PDB, 0x65c) does not fit past +0x24: retail STLport vectors are 12 bytes and
//   lists 4, so ReactionMask +0x30, DeedMask +0x3c, RelativeOpinion +0x48, PendingDeeds +0x54, LastFrameAppliedDeedEffect
//   +0x58, KnownDeeds[92] +0x1c8, TransientOffsets +0x338, ForcedAttitude +0x33c, the four flags +0x340, the threat
//   pointer +0x344 and FrameLastUpdatedUnknownThreat +0x34c (the landed SetOpinionReactionMask 0x00681E30 agrees).
// Shape: the masks are byte vectors of 18/79/92 entries filled with 1 (memset), the opinion set five zero floats; the
//   92 list heads are built by an inline counted loop; the def fields are read through the member pointer each call.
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

// STLport uninitialized_fill_n over a byte/float range: memset, then the end pointer from the argument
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
// Fidelity: scaffolding, not retail. STLport's bodies of the vector<float> functions that COpinionSet() calls, compiled for size as their homes 0x004538EB, 0x004516E7 and 0x00450E3A
// are; the constructor below still expands them. The two forced-inline helpers stay in place in the size copies, as in the homes.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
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
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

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

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00685C00 ??$GetSubDef@VCOpinionOfHeroDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCOpinionOfHeroDef@@@@@Z (was ?GetSubDef@CDefClassBase@@QAE_NAAV?$CDefPointer@VCOpinionOfHeroDef@@@@@Z)
class CDefClassBase { public:
    template <class T1> bool GetSubDef(CDefPointer<T1 const>*) const;   // 0x00685C00
};
struct CThingDefView {
    unsigned char  _pad[0x70];
    CDefClassBase* PDef;                            // +0x70
};

class CTCCreatureOpinionOfHero : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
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

CTCCreatureOpinionOfHero::CTCCreatureOpinionOfHero(CThing& parent)
    : CTCBase(parent)
    , LastOpinionReactionFrame(0)
    , NumberOfTimesHit(0.0f)
    , ToleranceToBeingHitOverride(-1.0f)
    , FrameToDecayNumberOfTimesHit(0x7fffffff)
    , AttitudeMask(18, true)
    , ReactionMask(79, true)
    , DeedMask(92, true)
    , ForcedAttitude(18)
    , InteractedFlag(false)
    , GreetedFlag(false)
    , HeroOpinionEnemy(false)
    , InFindAGuardAndYellForHelp(false)
    , PUnknownThreatOpinionSource(0)
    , FrameLastUpdatedUnknownThreat(0)
{
    ((CThingDefView*)ParentThing)->PDef->GetSubDef(reinterpret_cast<CDefPointer<COpinionOfHeroDef const>*>(&(PDef)));
    SetPersonalityOverride(PDef->PersonalityIndex, true);
    SetOpinionReactionMask(PDef->ReactionMaskIndex);
    SetOpinionDeedMask(PDef->DeedMaskIndex);
    for (long i = 0; i < 92; ++i) LastFrameAppliedDeedEffect[i] = -1;
}
