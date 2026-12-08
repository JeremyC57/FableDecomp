// NCreatureMode::CModeHoverBase::~CModeHoverBase() -- the compiler-generated destructor: release the particle effect, empty and free the anim queue,
//   destroy the current name and the hover-state table, then the inline CModeBase destructor (its vptr, then the weapon filter's group and vptr)
// Leaf: ??1CModeHoverBase@NCreatureMode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743D40, 111 bytes, thiscall, `ret`.
// Identity (agent BEH67, run uHV; PRIORITY beh67 Hover chain): FableWin.pdb ??1CModeHoverBase@NCreatureMode@@UAE@XZ (0x024C06C0, in the
//   tc_creature_mode_manager.obj run beside ??_GCModeHoverNormal 0x024C0680 and ??1CModeHoverNormal 0x024C0760; one PDB name set, used as proven,
//   owner 2026-11-30). Ego_r.pdb / FableWin.pdb type records: `~CModeHoverBase` is `public virtual compiler-generated` (virtual through
//   CModeBase's virtual destructor, hence UAE; R1: the class declares no destructor). Was ??1CModeHoverBase@NCreatureMode@@QAE@XZ on a row-local
//   novtable model with v00 stand-ins.
// Callers: the deleting destructors ??_GCModeHoverBase 0x008EC050, ??_GCModeHoverNormal 0x00744130 (after its Filter at +0x40) and
//   ??_GCModeWalkInAllDirections 0x007441A0 (after its CAnimFilterNoGroup at +0x40); the landed 0x00744040 / 0x00744160 objects' ??_G copies call it by
//   this spelling.
// Body: no own vptr store (the implicit destructor of a class whose virtuals the destructor never calls); members in reverse order: PParticleEffect
//   (~CBaseIntelligentPointer 0x00A01C10), AnimQueue (the STLport list: _List_base::clear out of line at 0x00742290, then the head node freed when
//   non-null), CurrentName (~CCharString 0x0099EAE0), HoverStates (each 0x18-byte CHoverState's AnimName, then the storage freed when non-null),
//   then CModeBase's inline destructor (FABLE_RETAIL_CMODEBASE_INLINE_DTOR: vptr 0x012673CC, ~Group, CAnimFilterBase vptr 0x0122FFCC).
// Model: no engine header models CModeHoverBase (as the landed 0x00744040 / 0x00744160); declared here on the typed CModeBase view with its PDB
//   members at retail offsets (Ego_r.pdb, retail STLport sizes: 12-byte vector, one-pointer list): HoverStates +0x1C, CurrentName +0x28,
//   PCurrentState +0x2C, CurrentMovementType +0x30, AnimQueue +0x34, PParticleEffect +0x38; CHoverState (Ego_r: AnimName, Area, MovementType,
//   MovementSpeed), CRadialArea (ThetaLow, ThetaHigh, RadHigh). The list's clear is declared only (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE), as
//   retail calls it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/EAnimUpdateMode.h"
namespace NCreatureMode {
class CModeHoverBase : public CTCCreatureModeManager::CModeBase {
public:
    class CRadialArea {                                                  // 12 bytes
    public:
        float ThetaLow;                                                  // +0x00
        float ThetaHigh;                                                 // +0x04
        float RadHigh;                                                   // +0x08
    };
    class CHoverState {                                                  // 0x18 bytes
    public:
        CCharString   AnimName;                                          // +0x00
        CRadialArea   Area;                                              // +0x04
        EMovementType MovementType;                                      // +0x10
        float         MovementSpeed;                                     // +0x14
    };
    class CHoverAnim;
    CModeHoverBase(CThing& thing);                                       // 0x008EAC40
    virtual void AnimUpdate(CAnimateThing& animation);                   // slot 2, 0x008EAC30
    virtual void OnActivate();                                           // slot 5, 0x008EACB0
    virtual void OnDeactivate();                                         // slot 6, 0x008EA9B0
    virtual float GetMovementSpeed(const C3DVector& direction, const C3DVector& facing, EMovementType type) const;   // slot 7, 0x008EA8A0
protected:
    virtual CCharString GetAnimPrefix() const = 0;                       // slot 12 (_purecall in 0x01287D14)
    virtual EAnimUpdateMode GetAnimUpdateType() const = 0;               // slot 13 (_purecall)
    virtual CCharString GetEffectName() const;                           // slot 14, 0x00743DD0
    virtual CCharString GetEffectHelperPointName() const;                // slot 15, 0x00743DF0
private:
    std::vector<CHoverState>                    HoverStates;             // +0x1C
    CCharString                                 CurrentName;             // +0x28
    CHoverState*                                PCurrentState;           // +0x2C
    EMovementType                               CurrentMovementType;     // +0x30
    std::list<CCountedPointer<CHoverAnim> >     AnimQueue;               // +0x34
    CIntelligentPointer<CThing>                 PParticleEffect;         // +0x38
};
}

namespace {
// Fidelity: scaffolding, not retail (the NF535-1 / NF542 form, as 0x00739DB0): the internal, never-called use below makes VC7.1 emit the implicit
//   destructor as a pick-any COMDAT, the copy retail kept at 0x00743D40 (the qualified call names ??1, not ??_G: GOTCHAS NF423). VC7.1 defines an
//   implicit member at its first use and compiles it under the inline_depth in force there, so this unreferenced inline use (it emits no code)
//   comes first, outside the inline_depth(0) region: inside it the member destructors would not expand (a 43-byte call chain under an EH frame).
inline void DefineModeHoverBaseDestructor(NCreatureMode::CModeHoverBase* mode)
{
    mode->NCreatureMode::CModeHoverBase::~CModeHoverBase();
}
#pragma inline_depth(0)
void EmitModeHoverBaseDestructor(NCreatureMode::CModeHoverBase* mode)
{
    mode->NCreatureMode::CModeHoverBase::~CModeHoverBase();
}
#pragma inline_depth()
}
