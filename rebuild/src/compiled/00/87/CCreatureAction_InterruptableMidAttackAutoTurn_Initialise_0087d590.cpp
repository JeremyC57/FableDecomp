// Leaf: ?Initialise@CCreatureAction_InterruptableMidAttackAutoTurn@@UAEXXZ
#define FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_VIRTUAL_MODEL
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN
#define FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN_IMPLICIT_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_GFANGLES_SIGNED_ROUNDING
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
#define FABLE_RETAIL_CANIMATIONENTRY_GETROTATION
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_STARTSCREENFADEOUT
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_ASSERT_DEAD_ARM

#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CDEFSTRING_NOTEQUAL
#define FABLE_RETAIL_WEAPON_ARROW_TRAIL_PASS26
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CARMOURDEF_AUGMENTATIONRESPONSE
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_HITLOCATIONS_ACTIVATE_PASS30
#define FABLE_RETAIL_HITLOCATION_ARMOUR_LOOKUP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_NOINLINE
#define FABLE_RETAIL_CTCOBJECTAUGMENTATIONS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_EXPANDED_RANGE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_MINION_SORT_POINTER_TRAITS_PASS31
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMQUERY
#define FABLE_RETAIL_STLP_PUSH_BACK_OUTOFLINE
#define FABLE_RETAIL_STLP_ANIMATION_SORT
#include "fable_string.h"

#include "engine/CThingCreatureBase.h"
#include "engine/CTCBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimComponentCombatMisc.h"
#include "engine/CAnimationSet.h"
#include "engine/CDefString.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CMeleeCombatAbilityDef.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCHitLocations.h"
#include "engine/EObjectAugmentationType.h"
#include "engine/CTCObjectAugmentations.h"
#include "engine/CArmourDef.h"
#include "engine/ThingAlive.h"
#include "engine/CCreatureAction_InterruptableMidAttackAutoTurn.h"

namespace std {
template<> _Vector_base<const CAnimationEntry*,allocator<const CAnimationEntry*> >::_Vector_base(
    size_t n, const allocator<const CAnimationEntry*>& allocator);
}

#include "fable_assert.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimComponentCombatFlourishTargetOffset.h"
#include "engine/CAnimComponentStrikeResponseAnim.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CRGBColour.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"
#include "engine/CCombatAction_GenericStrikeResponseKnockdown.h"
#include "engine/GFAngles.h"
#include "engine/GFIsNonZero.h"
#include "engine/GFSqr.h"

#include "engine/CombatActionTurningPredicate.h"

#define FABLE_RETAIL_STLP_REMOVE_IF_INLINE
#include "stlport/position_algorithms.h"

#include "engine/CCreatureActionInterruptableSetupTurningAnimation.inl"

// VC7.1 expands the two rotation comparators in different sort stages. The
// anonymous class and all of its template instantiations share this TU.
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#ifdef _MSC_VER
#pragma intrinsic(fabs)
#endif

#include "engine/CombatActionTurningPredicate.inl"

#include "stlport/animation_sort.inl"

#include "engine/CCreatureActionInterruptableInitialise.inl"
