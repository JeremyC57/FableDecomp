// CTCLightningOrb::~CTCLightningOrb() -- destroy the lightning orb component: the PSpline counted pointer, the PDef def pointer (released and cleared), the PTarget and PParent intelligent pointers, then ~CTCBase
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DCEDD, length 56 bytes (the plain `??1`).
// Leaf: ??1CTCLightningOrb@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Callees: CCountedPointer<NBBBMaths::CLinearSpline>::~CCountedPointer @ 0x004D76B8 (out of line, `this` in ecx; manifest
// label "_Dest_val<...>" propagated), the def's virtual slot 1 (Destroy, when its count drops to zero),
// CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (x2), CTCBase::~CTCBase @ 0x00686830 (tail jump).
// Layout: as the constructor 0x004DB4D7 (PParent +0x0c, PTarget +0x14, PDef +0x1c, Timer +0x20, LifeTime +0x24,
// NumFramesForSplineTraversal +0x28, PSpline +0x2c). Local model.
// Shape: the CTCLightningNode destructor's (0x004E769F): no vptr reset (the class declares no destructor), members destroyed
// in reverse order, the def pointer's `__forceinline` destructor releasing through the def object and clearing with
// `and dword ptr [esi+1Ch],0` (size-optimised TU); the `??1` is emitted through a `new CTCLightningOrb` factory.
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#pragma optimize("s", on)
class CThing;
struct CLinearSpline;

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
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

struct CLightningOrbDefPointer {                      // CDefPointer<CLightningOrbDef const>
    CDefBase* m_pDef;
    CLightningOrbDefPointer() : m_pDef(0) { }
    FABLE_FORCEINLINE ~CLightningOrbDefPointer()
    {
        if (m_pDef) {
            m_pDef->Release();
            m_pDef = 0;
        }
    }
};

struct CSplinePointer {                            // CCountedPointer<NBBBMaths::CLinearSpline>
    CLinearSpline* m_pObject;
    void*          m_pBlock;
    CSplinePointer() : m_pObject(0), m_pBlock(0) { }
    ~CSplinePointer();                             // 0x004D76B8
};

class CTCLightningOrb : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnDie();
 public:
    CIntelligentPointer<CThing> PParent;                       // +0x0c
    CIntelligentPointer<CThing> PTarget;                       // +0x14
    CLightningOrbDefPointer     PDef;                          // +0x1c
    long                        Timer;                         // +0x20
    long                        LifeTime;                      // +0x24
    long                        NumFramesForSplineTraversal;   // +0x28
    CSplinePointer              PSpline;                       // +0x2c
    CTCLightningOrb(CThing* owner) : CTCBase(*owner), Timer(-1), LifeTime(-1), NumFramesForSplineTraversal(1) { }
};

CTCLightningOrb* CreateLightningOrb(CThing* owner)
{
    return new CTCLightningOrb(owner);
}

#pragma optimize("", on)   // the copies of CIntelligentPointer<T>'s deleting destructor get the project's setting, as Fable.exe has them; the function above is not affected
