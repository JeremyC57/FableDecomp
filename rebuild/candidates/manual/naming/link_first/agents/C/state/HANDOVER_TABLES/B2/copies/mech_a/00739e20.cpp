// CTCCreatureModeManager::CModeBase::~CModeBase() -- destructor of the creature-mode base: own vtable, then the weapon-based anim filter dies (its group string, then the filter base's vtable)
// Leaf: ??1CModeBase@CTCCreatureModeManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00739E20, 26 bytes (+ padding to 32), __fastcall `ret`, no return value.
// Identity (label correction): the catalog's "pair<unsigned_long,C3DMeshVolume>" is propagated. The body stores vtable
//   0x012673CC (RTTI CTCCreatureModeManager::CModeBase), destroys the CCharString at +0xC and stores 0x0122FFCC (RTTI
//   CAnimFilterBase) at +8: Ego_r.pdb CModeBase (ParentThing +4, WeaponBasedFilter CAnimFilterOfGroup +8 = vptr, Group
//   +0xC, GroupCRC +0x10; FramesBeforeRemovingSelf +0x14, Active +0x18). CModeBase's scalar deleting destructor 0x00739EE0
//   (vtable slot 0) inlines the same body; the PDB name sets have ??1CModeBase@CTCCreatureModeManager@@UAE@XZ. Nine
//   callers: the derived modes' destructors (0x0073EB73 .. 0x008E39DD).
// Callee: CCharString::~CCharString @ 0x0099EAE0.
// Model: as the landed ~CModeHoverBase 0x00743D40 (which inlines this destructor): CAnimFilterOfGroup's implicit
//   destructor does not re-store its own vtable; CAnimFilterBase's inline user destructor stores 0x0122FFCC.
// Shape: an empty user destructor.
// Re-port (agent BEH68, run uMB; RN67-3, PRIORITY beh68): the strong out-of-line row on a row-local model is now the pick-any copy of the shared
//   header's inline destructor (engine/CTCCreatureModeManager.h FABLE_RETAIL_CMODEBASE_INLINE_DTOR, with the typed WeaponBasedFilter of
//   FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29), the uLS 0x00CDD2F0 form. Every landed object that defines the opt-in (0x008CC310, 0x00863110,
//   0x00743D40, ...) emits the same COMDAT, so the LNK2005 pairs against the old strong definition go. Same bytes.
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
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // 0x0041CCE4 as in Fable.exe
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
namespace {
// Fidelity: scaffolding, not retail (the NF535-1 / NF542 form, as 0x00CDD2F0 / 0x00873A10): this internal, never-called use makes VC7.1 emit the
//   header's inline destructor as a pick-any COMDAT, the copy retail kept at 0x00739E20 (the qualified call names ??1, not ??_G: GOTCHAS NF423).
#pragma inline_depth(0)
void EmitModeBaseDestructor(CTCCreatureModeManager::CModeBase* mode)
{
    mode->CTCCreatureModeManager::CModeBase::~CModeBase();
}
#pragma inline_depth()
}
