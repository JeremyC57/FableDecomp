// CTCPhysicsControlled::UpdateAdditionalImpulse() -- unless the thing manager pauses entities: gather the creatures (other than the owner) in the body's possible collision area, push away those that stand too close to the player, then push the player out of a creature that cannot be pushed
// Leaf: ?UpdateAdditionalImpulse@CTCPhysicsControlled@@AAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00725B70, 201 bytes (plain `ret`; PDB ?UpdateAdditionalImpulse@CTCPhysicsControlled@@AAEXXZ).
// Callees: CTCBase::GetThingManager() @ 0x00686AE0, virtual GetPossibleCollidedWithArea() const slot 98 (+0x188, C2DBoxI by hidden pointer),
//   CTCPhysicsBase::GetThingSearchTools() const @ 0x006AFD40, CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase, ...> @ 0x00725F10,
//   for_each over CApplyAdditionalPlayerImpulseIfTooClose @ 0x00726610 (call at 0x00725C13), _For_each over
//   CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature @ 0x00726660 (call at 0x00725C20), free @ 0x00BFEA14.
// Correction (2026-12-31): the first functor was written as CApplyAdditionalImpulseIfInCombatAndTooClose, which belongs to CTCPhysicsNavigator
//   (24 bytes, 0x00726BE0 and 0x00727500). The loop at 0x00726610 calls 0x00726340, and FableWin.pdb has CApplyAdditionalPlayerImpulseIfTooClose
//   (20 bytes) in tc_physics_controlled.obj.
// Shape: the body of GetAllThingsInRoughArea and of both loops stand in the unit, so VC7.1 sees that the vector's address does not escape:
//   begin / end stay in edi / ebp across both calls and the storage is freed through edi.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_SEARCHTOOLS
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSCONTROLLED
#define FABLE_RETAIL_CTCPHYSICSCONTROLLED_MOVE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_MOVE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_ALLPAUSE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#include "fable_compiler.h"
class CTCMapwho;
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_IsNot.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPhysicsStandard.h"
#include "engine/CTCPhysicsControlled.h"
#include "engine/CApplyAdditionalPlayerImpulseIfTooClose.h"
#include "engine/CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature.h"

namespace std {
// The worker of the STL that both PDBs name for this instance; 0x00726660.
template <class _InputIter, class _Function>
_Function FABLE_FASTCALL _For_each(_InputIter __first, _InputIter __last, _Function __f)
{
    for ( ; __first != __last; ++__first)
        __f(*__first);
    return __f;
}
}

void CTCPhysicsControlled::UpdateAdditionalImpulse()
{
    if (GetThingManager().IsNonScriptedEntitesPauseMode())
        return;
    if (GetThingManager().IsAllEntitesPauseMode())
        return;
    std::vector<CThingCreatureBase*> creatures;
    C2DBoxI area = GetPossibleCollidedWithArea();
    GetThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(area, CThingFilter_IsNot(*ParentThing), creatures);   // 0x00725F10
    std::for_each(creatures.begin(), creatures.end(), CApplyAdditionalPlayerImpulseIfTooClose(Position, Radius, *this));   // 0x00726610
    std::_For_each(creatures.begin(), creatures.end(), CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature(*this));   // 0x00726660
}
