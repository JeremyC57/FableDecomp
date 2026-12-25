// CTCWillEnflame::`scalar deleting destructor'(unsigned int) -- this class's vtable, ~PTarget (+0x21), ~PItemRemoved (+0x18), the PDef release (+0x10), ~CTCBase as a call, then operator delete when bit 0 of the flag is set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007A50F0, length 78 bytes.
// Leaf: ??_GCTCWillEnflame@@UAEPAXI@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (twice), CTCBase::~CTCBase @ 0x00686830,
// operator delete @ 0x00BFE9BC. Vtable 0x0126C824 = CTCWillEnflame (rtti-vtables.tsv, slot 0 is this body); the chunk label
// "CTCActionUseBuyOrSteal::`vector_deleting_destructor'" is propagated and rejected.
// Ego_r.pdb CTCWillEnflame (0x2c bytes): EnflameActionInitialised +0x0c, Released +0x0d, PDef +0x10, SpellLevel +0x14, PItemRemoved +0x18, IsZTargetting +0x20, PTarget +0x21 (the 8-byte intelligent pointer sits UNALIGNED right after the bool).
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

class CTCWillEnflame : public CTCBase {   // vtable 0x0126C824
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    FABLE_FORCEINLINE virtual ~CTCWillEnflame() { }
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
public:
    bool                EnflameActionInitialised;   // +0x0c
    bool                Released;              // +0x0d
    CDefPointer         PDef;                  // +0x10 CDefPointer<CSpecialAbilitiesEnflameDef const>
    long                SpellLevel;            // +0x14
    CIntelligentPointer<CThing> PItemRemoved;          // +0x18 CIntelligentPointer<CThing>
    bool                IsZTargetting;         // +0x20
    CIntelligentPointer<CThing> PTarget;               // +0x21 CIntelligentPointer<CThing> (unaligned)
    CTCWillEnflame(CThing& owner) : CTCBase(owner) { }   // model constructor: pulls the vtable into the TU
};

CTCWillEnflame* Create_CTCWillEnflame(CThing& owner)
{
    return new CTCWillEnflame(owner);
}