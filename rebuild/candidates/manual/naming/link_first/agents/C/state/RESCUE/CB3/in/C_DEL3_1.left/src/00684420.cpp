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
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_FORCEINLINE
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY     // ~_List_base<long> 0x0042AB73, <COpinionTransientOffset> 0x00450DAB are calls in retail
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
#include "fable_compiler.h"
#include <string.h>
class CCharString; class CPersistContext; enum ETCInterfaceType;
class CThing;
extern "C" void __cdecl free(void* block);             // 0x00BFEA14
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
    void clear() { node* cur = head->next; while (cur != head) { node* tmp = cur; cur = cur->next; free(tmp); } head->next = head; head->prev = head; }
    ~CRetailList() { clear(); if (head) free(head); }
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
    ~CRetailMaskVector() { if (_M_start) free(_M_start); }
    FABLE_FORCEINLINE CRetailMaskVector(unsigned int count, bool value) : _M_start(0), _M_finish(0), _M_end_of_storage(0)
    {
        _M_start = _M_end_of_storage.allocate(count);
        _M_end_of_storage._M_data = _M_start + count;
        _M_finish = UninitializedFillZeroOr(_M_start, count, value);
    }
};

class COpinionSet { public:                                // five opinion values (vector<float>)
    float* _M_start;
    float* _M_finish;
    SAllocProxy<float> _M_end_of_storage;
    ~COpinionSet() { if (_M_start) free(_M_start); }
    FABLE_FORCEINLINE COpinionSet() : _M_start(0), _M_finish(0), _M_end_of_storage(0)
    {
        _M_start = _M_end_of_storage.allocate(5);
        _M_end_of_storage._M_data = _M_start + 5;
        _M_finish = UninitializedFillZeroOr(_M_start, 5, 0);
    }
};

class COpinionTransientOffset { public: unsigned char _body[0x18]; };

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                                // CCharString() 0x0099E4B0, ~CCharString 0x0099EAE0
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"                          // CDefPointer<T> (forced-inline release)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"                  // ~CBaseIntelligentPointer 0x00A01C10
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"                         // GetSubDef<T> 0x00685C00
#include "engine/COpinionOfHeroDef.h"
#include "engine/COpinionPersonalityDef.h"

class COpinionPersonalityDef;

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00685C00 ??$GetSubDef@VCOpinionOfHeroDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCOpinionOfHeroDef@@@@@Z (was ?GetSubDef@CDefClassBase@@QAE_NAAV?$CDefPointer@VCOpinionOfHeroDef@@@@@Z)

class CTCCreatureOpinionOfHero : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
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
    CDefPointer<const COpinionOfHeroDef>       PDef;                          // +0x1c
    CDefPointer<const COpinionPersonalityDef>  PPersonalityDef;               // +0x20
    CRetailMaskVector                    AttitudeMask;                  // +0x24
    CRetailMaskVector                    ReactionMask;                  // +0x30
    CRetailMaskVector                    DeedMask;                      // +0x3c
    COpinionSet                          RelativeOpinion;               // +0x48
    std::list<long>                      PendingDeeds;                  // +0x54
    long                                 LastFrameAppliedDeedEffect[92];   // +0x58
    CRetailList<long>                    KnownDeeds[92];                // +0x1c8
    std::list<COpinionTransientOffset> TransientOffsets;              // +0x338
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
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
    SetPersonalityOverride(PDef->Personality, true);
    SetOpinionReactionMask(PDef->ReactionMask);
    SetOpinionDeedMask(PDef->DeedMask);
    for (long i = 0; i < 92; ++i) LastFrameAppliedDeedEffect[i] = -1;
}