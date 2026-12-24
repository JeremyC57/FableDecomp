// CTCLightningNode::~CTCLightningNode() -- destroy the lightning node component: the LightningBranches vector, the PDef def pointer (released and cleared), the three intelligent pointers, then ~CTCBase
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E769F, length 64 bytes (the plain `??1`).
// Leaf: ??1CTCLightningNode@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Callees: the vector<CCountedPointer<CLightningBranch>> destructor @ 0x004E40A0 (out of line; manifest label
// "CActiveFile::OnReadFinished" propagated), the def's virtual slot 1 (Destroy, when its count drops to zero),
// CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (x3), CTCBase::~CTCBase @ 0x00686830 (tail jump).
// Layout: as the constructor 0x004E6D17 (PParent +0x0c, PSourceOfFaction +0x14, PSourceOfHit +0x1c, PDef +0x24,
// LightningBranches +0x2c). Local model.
// Shape: no vtable store at entry -- the class declares no destructor (VC7.1 drops the vptr reset in a compiler-generated
// destructor); the members die in reverse order. The def pointer's inline destructor is `if (m_pDef) { m_pDef->Release();
// m_pDef = 0; }` with the count decrement on the def object (`dec [ecx+4] ; jne ; call [eax+4]`) and the clear surviving as
// `and dword ptr [esi+24h],0`; the intelligent-pointer destructors add nothing to the out-of-line base destructor. The
// `??1` is emitted through a `new CTCLightningNode` factory (the `??_G` calls it out of line). Size-optimised TU (the
// `and` zero store); the def pointer's destructor and Release are `__forceinline` (the size TU would call them).
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#pragma optimize("s", on)
class CThing;
struct CLightningBranchPointer;


class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;


struct CDefBase {                                  // counted def: vptr, count at +4
    virtual void v00();
    virtual void Destroy();                        // slot 1
    long m_count;                                  // +0x04
    FABLE_FORCEINLINE void Release()
    {
        if (--m_count == 0)
            Destroy();
    }
};

struct CLightningDefPointer {                      // CDefPointer<CLightningDef const>
    CDefBase* m_pDef;
    CLightningDefPointer() : m_pDef(0) { }
    FABLE_FORCEINLINE ~CLightningDefPointer()
    {
        if (m_pDef) {
            m_pDef->Release();
            m_pDef = 0;
        }
    }
};


class CTCLightningNode : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnKill();
    virtual void OnRemove();
public:
    class CLightningBranch;
    CIntelligentPointer<CThing>       PParent;            // +0x0c
    CIntelligentPointer<const CThing> PSourceOfFaction;   // +0x14
    CIntelligentPointer<CThing>       PSourceOfHit;       // +0x1c
    CLightningDefPointer              PDef;               // +0x24
    long                              Timer;              // +0x28
    std::vector<CCountedPointer<CLightningBranch> > LightningBranches;  // +0x2c
    CTCLightningNode(CThing* owner) : CTCBase(*owner), Timer(0) { }
};

CTCLightningNode* CreateLightningNode(CThing* owner)
{
    return new CTCLightningNode(owner);
}

#pragma optimize("", on)   // the copies of CIntelligentPointer<T>'s deleting destructor get the project's setting, as Fable.exe has them; the function above is not affected
