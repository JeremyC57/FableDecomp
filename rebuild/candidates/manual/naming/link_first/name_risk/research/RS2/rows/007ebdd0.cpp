// CTCActionUseBed::~CTCActionUseBed() -- leave the global update list, drop both thing pointers, release the action-use def, then ~CTCBase
// Leaf: ??1CTCActionUseBed
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EBDD0, length 62 bytes.
// Callees: CTCBase::RemoveFromGlobalTCs @ 0x00686DF0 (landed; `this` in ecx), CBaseIntelligentPointer::
// ~CBaseIntelligentPointer @ 0x00A01C10 (PThingUser +0x2b, then PBuilding +0x23), the def's virtual slot 1
// (`call [eax+4]`) when the release drops the count to zero, CTCBase::~CTCBase @ 0x00686830 (tail jump).
// Own vtable 0x0123F784 = CTCActionUseBed (rtti-vtables.tsv); the constructor is 0x004DABBC.
//
// Layout = Ego_r.pdb CTCActionUseBed (byte-packed, see the constructor): the two CIntelligentPointer<CThing>
// members sit at the unaligned +0x23 / +0x2b; CTCActionUseBase owns CDefPointer<CActionUseDef>
// PActionUseDef at +0x0c.
// Shape: own vtable store, the body's RemoveFromGlobalTCs, the members in reverse order, then the
// intermediate base's IMPLICIT destructor -- it stores no vtable of its own and only runs the def
// pointer's inline release (`if (p) { if (--p->count == 0) p->Delete(); p = 0; }` through a local copy
// held in ecx) -- and the root destructor as a tail jump.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCActionUseBase.h"
class CCharString; class CPersistContext; class CThing;
class CThing;





#pragma pack(push, 1)
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

class CTCActionUseBed : public CTCActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCActionUseBed();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
    virtual void OnActionUse(CThing &);
    virtual void GlobalUpdate(bool);
 public:                 // vtable 0x0123F784
    bool                    WaitingForFadeOut;              // +0x14
    bool                    WaitingForFadeIn;               // +0x15
    bool                    InAtomicAction;                 // +0x16
    bool                    WaitingForConfirmation;         // +0x17
    long                    PlayerNumberOfThingUsingBed;    // +0x18
    long                    Cost;                           // +0x1c
    bool                    UseableByHero;                  // +0x20
    bool                    OwnedByHero;                    // +0x21
    bool                    ForceTrespassOnceFadedOut;      // +0x22
    CBaseIntelligentPointer PBuilding;                      // +0x23
    CBaseIntelligentPointer PThingUser;                     // +0x2b
};
#pragma pack(pop)

CTCActionUseBed::~CTCActionUseBed()
{
    RemoveFromGlobalTCs();
}