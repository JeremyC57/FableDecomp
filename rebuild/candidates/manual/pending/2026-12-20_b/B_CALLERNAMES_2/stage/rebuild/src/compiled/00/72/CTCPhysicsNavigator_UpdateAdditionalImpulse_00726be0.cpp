// CTCPhysicsNavigator::UpdateAdditionalImpulse() -- clear the additional impulse; when the feature is on and the owner creature is busy with an action, pushable and pushable by self-avoidance, gather the other things in the area it could reach this frame and let each one that is in combat and too close add to its impulse
// Leaf: ?UpdateAdditionalImpulse@CTCPhysicsNavigator@@AAEXXZ
// Name fix (NF239, 2026-11-22, CODEXP27 L52): private in Ego_r + FableWin publics (?UpdateAdditionalImpulse@CTCPhysicsNavigator@@AAEXXZ);
//   the landed caller 0x00726CE0 already binds that spelling. Was public (QAE). Same bytes.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: the local C2DCoordI removed too (engine/C3DVector.h includes engine/C2DCoordI.h, Ego_r TPI 0xa59e: public long X/Y, size 8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00726BE0, 254 bytes, plain `ret`.
// Callees: CThingCreatureBase::IsPerformingAnyAction() const 0x006622A0, the physics TC's virtual slot 83 (+0x14c,
//   IsPushableByHero as the landed 0x00715710), NCreatureMode::IsPhysicsPushableBySelfAvoidance(const CThing&) 0x0085FE60
//   (__fastcall), CTCPhysicsNavigator::GetPossibleCollidedWithAreaWithImpulse 0x007267C0 (landed), CTCPhysicsBase::
//   GetThingSearchTools() const 0x006AFD40, CThingSearchTools::GetAllThingsInRoughArea<CThingFilter_IsNot> 0x00725F10,
//   std::_For_each<CThingCreatureBase**, CApplyAdditionalImpulseIfInCombatAndTooClose> 0x00727500 (__fastcall, hidden
//   result in ecx, first in edx, the 0x18-byte functor by value), free 0x00BFEA14.
// Globals: the additional-impulse enable byte 0x0137574A (name descriptive).
// Layout: Ego_r.pdb CTCPhysicsNavigator (pack 1: AdditionalImpulse +0x95); CTCPhysicsBase Position +0x0c, Radius +0x34;
//   CThing physics TC +0x60; CApplyAdditionalImpulseIfInCombatAndTooClose {Position, Radius, Owner, OwnerCreature}.
// Shape: the impulse is cleared by a chained `X = Y = Z = 0` (Z stored first, one zero register); the functor is built in
//   place by an inline (position, float radius, owner) ctor that takes the owner creature from owner->ParentThing; the
//   C3DVector copy is memberwise; GetAllThingsInRoughArea has a same-TU stand-in (as the landed 0x0092E950) so the result
//   vector does not escape and its start stays in esi for the freeing destructor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_SEARCHTOOLS
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR_MOVE_PASS27
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCREATUREMODE_PUSHABLEBYSELFAVOIDANCE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#include "fable_compiler.h"
class CTCMapwho;
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_IsNot.h"
#include "stlport/fable_containers.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPhysicsNavigator.h"
#include "engine/NCreatureMode.h"

namespace NGlobalConsole { extern bool AllowCreatureActionRepulsion; }   // 0x0137574A

class CApplyAdditionalImpulseIfInCombatAndTooClose { public:   // 0x18 bytes (Ego_r.pdb)
    C3DVector           Position;                   // +0x00
    float               Radius;                     // +0x0c
    CTCPhysicsBase*     Owner;                      // +0x10
    CThingCreatureBase* OwnerCreature;              // +0x14
    FABLE_FORCEINLINE CApplyAdditionalImpulseIfInCombatAndTooClose(const C3DVector& position, float radius, CTCPhysicsBase& owner)
        : Position(position), Radius(radius), Owner(&owner), OwnerCreature((CThingCreatureBase*)&owner.GetParentThing()) { }
};
namespace std {
template <class TIterator, class TFunction>
TFunction __fastcall _For_each(TIterator first, TIterator last, TFunction function);   // 0x00727500 (this instantiation)
}

void CTCPhysicsNavigator::UpdateAdditionalImpulse()
{
    AdditionalImpulse.X = AdditionalImpulse.Y = AdditionalImpulse.Z = 0.0f;
    if (NGlobalConsole::AllowCreatureActionRepulsion) {
        CThingCreatureBase* creature = (CThingCreatureBase*)ParentThing;
        if (creature->IsPerformingAnyAction() && creature->GetPhysicsTC()->IsPushableByHero()
            && NCreatureMode::IsPhysicsPushableBySelfAvoidance(*creature)) {
            std::vector<CThingCreatureBase*> creatures;
            C2DBoxI area = GetPossibleCollidedWithAreaWithImpulse(C3DVector(1.0f, 1.0f, 0.0f));
            GetThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(area, CThingFilter_IsNot(*ParentThing), creatures);   // 0x006AFD40
            std::_For_each(creatures.begin(), creatures.end(),
                           CApplyAdditionalImpulseIfInCombatAndTooClose(Position, Radius, *this));
        }
    }
}
