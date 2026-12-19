// CTCCombat::IsBlocking() const -- the Blocking flag
// Leaf: ?IsBlocking@CTCCombat@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007331E0, oracle length 4 bytes.
// Retail bytes:  mov al,[ecx+63h] ; ret
// engine/CTCCombat.h (Ego_r TPI, retail branch FABLE_RETAIL_CTCCOMBAT): bool Blocking +0x63.
// Name (LF4 link-first, 2026-12-19): Ego_r.pdb 0x0074B380 + FableWin.pdb 0x024FD6A0 ?IsBlocking@CTCCombat@@QBE_NXZ, the spelling the retail
//   callers bind at 0x007331E0 (eight call sites, among them CTCBoastUI::Activate 0x0056BD92); was a made-up byte accessor on a padded view.
// Form: the in-class body of engine/CTCCombat.h (the include set of the landed caller 0x007348C0), emitted here as a pick-any COMDAT by the
//   address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a NODUPLICATES home", the r16 / 0x008C3510 form).
//   0x007348C0 and 0x00734C60 emit the same copy (comdat_cmp IDENTICAL).
#define FABLE_RETAIL_CTCCOMBAT_ISTOBLOCK_PASS30
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_STLP_MULTIMAP_PASS22_ATMOS_ITERATION
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CHITPARAMETERS_VECTOR_MEMBERS
#define FABLE_RETAIL_CHITPARAMETERS_AUGMENTATIONS
#define FABLE_RETAIL_CHITPARAMETERS_BLOCKABLE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITY_MEMBERS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_MIXED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/C3DVector.h"
#include "engine/ECombatAbilityInterfaceType.h"
#include "engine/EWeaponClass.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ThingAlive.h"
#include "engine/CWorld.h"
#include "engine/CHitParameters.h"
#include "engine/CTCCombat.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CCombatAbilityBlockingData.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/GFCos.h"
#include "engine/NCreatureMode.h"
#include "stlport/fable_algorithm.h"
#include "fable_assert.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef bool (CTCCombat::*IsBlockingPtr)() const;
IsBlockingPtr AddressOfIsBlocking() { return &CTCCombat::IsBlocking; }
}
