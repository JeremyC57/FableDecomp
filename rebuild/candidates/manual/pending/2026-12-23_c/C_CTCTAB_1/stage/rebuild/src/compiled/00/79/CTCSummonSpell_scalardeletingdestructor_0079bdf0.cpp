// CTCSummonSpell::`scalar deleting destructor'(unsigned int) -- this class's vtable, ~PItemRemoved (+0x2c), ~Minion (+0x11), the PDef release (+0x0c), ~CTCBase as a call, then operator delete when bit 0 of the flag is set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079BDF0, length 78 bytes.
// Leaf: ??_GCTCSummonSpell@@UAEPAXI@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (twice), CTCBase::~CTCBase @ 0x00686830,
// operator delete @ 0x00BFE9BC. Vtable 0x0126C2B4 = CTCSummonSpell (rtti-vtables.tsv, slot 0 is this body); the chunk label
// "CTCActionUseBuyOrSteal::`vector_deleting_destructor'" is propagated and rejected.
// Ego_r.pdb CTCSummonSpell (0x38 bytes): PDef +0x0c, JustReleased +0x10, Minion +0x11 (the 8-byte intelligent pointer sits UNALIGNED right after the bool), FadeInTimer +0x1c .. CurTimer +0x28, PItemRemoved +0x2c, CutSceneCancelled +0x34.
// Shape: the inline virtual destructor has an empty body, so after the vtable store only the member destructors run, in
// reverse declaration order: the two intelligent pointers (no destructor of their own -- the base destructor is called
// directly, no vtable store), then the def pointer's inline release (pointer in a local, clear inside the non-null arm).
// The intelligent pointer classes are declared under `#pragma pack(1)` so the PDB's unaligned member offsets come out;
// the `__forceinline` destructor and the inline model constructor + `new` factory put `??_G` (with the body inlined)
// into the TU. engine/CTCBase.h is a flattened POD, so the polymorphic CTCBase is modelled locally.
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CThing;
class CBaseObject;


struct CDefPointee {                           // counted def: count at +4, slot 1 destroys
    virtual void v00();
    virtual void Destroy();                    // slot 1 (+4)
    long m_refCount;                           // +0x04
};

struct CDefPointer {                           // CDefPointer<T const>
    CDefPointee* m_pDef;
    CDefPointer() : m_pDef(0) { }
    FABLE_FORCEINLINE ~CDefPointer()
    {
        CDefPointee* def = m_pDef;
        if (def) {
            if (--def->m_refCount == 0)
                def->Destroy();
            m_pDef = 0;
        }
    }
};

#pragma pack(push, 1)
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

#pragma pack(pop)

class CTCSummonSpell : public CTCBase {   // vtable 0x0126C2B4
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    FABLE_FORCEINLINE virtual ~CTCSummonSpell() { }
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
public:
    CDefPointer         PDef;                  // +0x0c CDefPointer<CSpecialAbilitiesSummonSpellDef const>
    bool                JustReleased;          // +0x10
    CIntelligentPointer<CThing> Minion;                // +0x11 CIntelligentPointer<CThingAICreature> (unaligned)
    long                FadeInTimer;           // +0x1c
    long                CurFadeInTimer;        // +0x20
    long                SpellLevel;            // +0x24
    long                CurTimer;              // +0x28
    CIntelligentPointer<CThing> PItemRemoved;          // +0x2c CIntelligentPointer<CThing>
    bool                CutSceneCancelled;     // +0x34
    CTCSummonSpell(CThing& owner) : CTCBase(owner) { }   // model constructor: pulls the vtable into the TU
};

CTCSummonSpell* Create_CTCSummonSpell(CThing& owner)
{
    return new CTCSummonSpell(owner);
}