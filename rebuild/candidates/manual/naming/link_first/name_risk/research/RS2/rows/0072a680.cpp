// CTCActionUseBuyOrSteal::~CTCActionUseBuyOrSteal() -- this class's vtable, leave the global update list, destroy PPerformer, release the action-use def (count at +4, virtual slot 1 at zero, pointer cleared), then the CTCBase destructor as the tail jump
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0072A680, length 54 bytes.
// Callees: CTCBase::RemoveFromGlobalTCs @ 0x00686DF0 (landed), CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10,
// CTCBase::~CTCBase @ 0x00686830 (manifest label "~CChunkedFileChunk" is propagated). Vtable 0x0126679C.
// Shape: the body is RemoveFromGlobalTCs(); the members then die in reverse order. CIntelligentPointer has no destructor
// of its own (the base destructor runs directly, no vtable store), and CTCActionUseBase's IMPLICIT destructor stores no
// vtable either (its out-of-line copy @ 0x004DA967 has none) -- it only runs the CDefPointer member's inline release:
// the def pointer is read into a local (ecx) so `dec [ecx+4] ; jne ; call [eax+4]` reuses it, and the clear sits inside
// the non-null arm. The derived destructor is non-virtual here so the TU emits only `??1`.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "engine/CTCActionUseBase.h"
class CCharString; class CThing;
class CThing;
class CBaseObject;


struct CDefPointee {                           // counted def: count at +4, slot 1 destroys
    virtual void v00();
    virtual void Destroy();                    // slot 1 (+4)
    long m_refCount;                           // +0x04
};


class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"



struct CTCActionUseBuyOrSteal : CTCActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCActionUseBuyOrSteal();
    virtual void OnActionUse(CThing &);
    virtual void GlobalUpdate(bool);
   // vtable 0x0126679C
    CIntelligentPointer<CThing> PPerformer;            // +0x14
    bool WaitingForConfirmation;               // +0x1c
};

CTCActionUseBuyOrSteal::~CTCActionUseBuyOrSteal()
{
    RemoveFromGlobalTCs();
}