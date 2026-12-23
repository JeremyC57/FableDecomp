// CMouseCursor::GetScaledSize() -- the sprite size with each axis multiplied by the front-end UI scale
// Leaf: ?GetSize@CMouseCursor@NUISystem@@UBE?AVC2DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055C600, length 80 bytes.
// Callees: CSprite::GetSize @ 0x0041A850 (C2DVector by hidden pointer, `this` passed through), CFrontEndManager::GetInstance
// @ 0x0041E5F2 (`__fastcall`, no arguments), CManager::GetUIScale @ 0x0041CF47 (C2DVector by hidden pointer).
// Class attribution: manifest label "CGameScriptInterface::ClearGossip" is propagated; the body sits among the CMouseCursor
// functions (0x0055C5B0 TurnToPointer, 0x0055C650 CMouseCursor::CMouseCursor) and `this` is handed to CSprite::GetSize, so it is
// the sprite-derived cursor's method -- provisional.
// Shape: 16 bytes of frame = the size local and the scale temporary; each axis is `scale * size` (`fld size ; fmul [scale]`),
// the X product stored back to the local and the Y product left on the FPU stack and written straight into the result.
// Name fix (agentNF6 2026-11-10): NUISystem::CManager::GetUIScale 0x0041CF47 is const (?GetUIScale@CManager@NUISystem@@QBE?AVC2DVector@@XZ, Ego_r.pdb / FableWin.pdb; engine/NUISystem_CManager.h).
// WN1B (wfn1, 2026-12-01; one-binder closure; PROBE): the size callee 0x0041A850 is the virtual const NUISystem::CSprite::GetSize()
//   (Ego_r.pdb / FableWin.pdb ?GetSize@CSprite@NUISystem@@UBE?AVC2DVector@@XZ, the target's self; engine/NUISystem_CSprite.h slot 23),
//   called base-qualified (a direct call). The sprite base is the shared header class (R520-2: a vfptr cannot go into the row-local
//   model). Was ?GetSize@CSprite@@QAE?AVC2DVector@@XZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CCountedPointer.h"
#include "engine/NUISystem_CSprite.h"
class C2DVector;
namespace NUISystem { enum EEvent; }

namespace NUISystem { class CManager { public:
    static CManager* __fastcall GetInstance();   // 0x0041E5F2
    C2DVector GetUIScale() const;                         // 0x0041CF47
}; }

namespace NUISystem { 
struct CMouseCursor : NUISystem::CSprite {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CMouseCursor();
    virtual void Initialise();
    virtual void Update(float);
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void TurnToHand();
    virtual void TurnToClosedHand();
    virtual void TurnToPointer();
    virtual C2DVector GetPosition() const;
    virtual C2DVector GetSize() const;

    
};
}namespace NUISystem {

C2DVector CMouseCursor::GetSize() const
{
    C2DVector size = NUISystem::CSprite::GetSize();
    size.X = NUISystem::CManager::GetInstance()->GetUIScale().X * size.X;
    size.Y = NUISystem::CManager::GetInstance()->GetUIScale().Y * size.Y;
    return size;
}
}
