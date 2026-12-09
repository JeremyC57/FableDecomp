// NCreatureMode::CModeHoverNormal::GetAnimFilter() const -- returns the mode's own animation filter (Filter)
// Leaf: ?GetAnimFilter@CModeHoverNormal@NCreatureMode@@UBEABVCAnimFilterBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007440D0, thiscall, `ret`.
// Identity (agentFAM03 proof, re-verified by agentFAM04): slot 4 of NCreatureMode::CModeHoverNormal's vtable 0x012687FC (the slot holds this body in 1 vtable(s), owner NCreatureMode::CModeHoverNormal); the Xbox 360 Test PDB virtual order (third source) aligned on 8 TLC-named slots of that vtable puts GetAnimFilter(void) at this slot [gap kind GS]; Ego_r/FableWin name set: ?GetAnimFilter@CModeHoverNormal@NCreatureMode@@UBEABVCAnimFilterBase@@XZ; `ret` matches the signature.
// Was: NCreatureMode::CModeHoverNormal::vfunc_4 (rebuild/src/compiled/00/74/gapscan_sub007440d0_007440d0.cpp).
// Re-port (agent DEF65, run hover3; PRIORITY beh71): the minimal row-local CModeHoverBase (opaque members) replaced by the shared
//   engine/NCreatureMode_CModeHoverBase.h (Ego_r.pdb layout at retail offsets, sizeof 0x40; the derived Filter at +0x40, `lea eax,[ecx+40h]`). Same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CANIMFILTER
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/NCreatureMode_CModeHoverBase.h"
namespace NCreatureMode {
class CModeHoverNormal : public CModeHoverBase {                         // the landed 0x00744040 declaration
public:
    CModeHoverNormal(CThing& thing);                                     // 0x00744040
    virtual unsigned long GetType() const;                               // 0x007440C0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x007440D0
protected:
    virtual CCharString GetAnimPrefix() const;                           // 0x007440E0
    virtual EAnimUpdateMode GetAnimUpdateType() const;                   // 0x00744100
    virtual CCharString GetEffectName() const;                           // 0x00744110
private:
    CAnimFilterOfGroup Filter;                                           // +0x40
};
const CAnimFilterBase& CModeHoverNormal::GetAnimFilter() const
{
    return Filter;
}
}
