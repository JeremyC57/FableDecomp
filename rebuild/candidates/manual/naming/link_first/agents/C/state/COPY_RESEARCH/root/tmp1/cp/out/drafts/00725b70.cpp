// CTCPhysicsControlled::UpdateAdditionalImpulse() -- unless the thing manager pauses entities: gather the creatures (other than the owner) in the body's possible collision area and apply the player impulse if too close and the player-inside-unpushable-creature impulse to each
// Leaf: ?UpdateAdditionalImpulse@CTCPhysicsControlled@@AAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00725B70, 201 bytes (plain `ret`; PDB ?UpdateAdditionalImpulse@CTCPhysicsControlled@@AAEXXZ).
// Callees: CTCBase::GetThingManager() @ 0x00686AE0 (NonScriptedEntitesPauseMode +0x54, AllEntitesPauseMode +0x55; PDB +0x68/+0x69),
//   virtual GetPossibleCollidedWithArea() const slot 98 (+0x188, C2DBoxI by hidden pointer), CTCBase::PeekThingSearchTools() const
//   @ 0x006AFD40, CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase, ...> @ 0x00725F10, std::for_each<CThingCreatureBase**,
//   CApplyAdditionalPlayerImpulseIfTooClose> @ 0x00726610 and <..., CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature>
//   @ 0x00726660 (both `__fastcall`, PDB YI; the manifest labels of 0x00725F10/0x00726660 are other instantiations), free @ 0x00BFEA14.
// Shape: the area box is a function-scope named local; the shared body of the GetAllThingsInRoughArea instantiation
//   (engine/CThingSearchTools.h, 0x00725F10) and those of the two std::for_each instantiations let VC7.1 see that
//   the vector's address never escapes, so begin/end stay in edi/ebp across both calls, the first functor result temporary
//   reuses the vector's words and the storage is freed through edi.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_SEARCHTOOLS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_ALLPAUSE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
// the switches of 0x00725F10, GetAllThingsInRoughArea<CThingCreatureBase, .., CThingFilter_IsNot>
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
// Inline-budget: noinline (shared-header switch _STLP_VECTOR_OVERFLOW_OUTOFLINE) -- _M_insert_overflow in the copy of 0x00725F10, which calls it in Fable.exe.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingManager.h"
#include "engine/CThingCreatureBase.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_IsNot.h"
class CTCPhysicsControlled;
class CApplyAdditionalPlayerImpulseIfTooClose {   // 0x14 bytes, passed by value
public:
    C3DVector Position;
    float     Radius;
    CTCPhysicsBase* Owner;
    CApplyAdditionalPlayerImpulseIfTooClose(const C3DVector& position, float radius, CTCPhysicsBase* owner)
        : Position(position), Radius(radius), Owner(owner) { }
    void operator()(CThingCreatureBase* other);         // 0x00726340
};
class CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature {
public:
    CTCPhysicsBase* Player;                             // Ego_r.pdb layout
    CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature(CTCPhysicsBase& player) : Player(&player) { }   // FableWin.pdb ??0
    void operator()(CThing* thing) const;
};
namespace std {
// std::for_each, instantiated in this TU (0x00726610 / 0x00726660, __fastcall). STLport's name; Ego_r.pdb and FableWin.pdb were built with
// another library and have its worker ??$_For_each@PAPAVCThingCreatureBase@@V...@@@std@@YI?AV...@PAPAVCThingCreatureBase@@0V1@@Z.
template <class _InputIter, class _Function>
__declspec(noinline) _Function __fastcall for_each(_InputIter __first, _InputIter __last, _Function __f)
{
    for ( ; __first != __last; ++__first)
        __f(*__first);
    return __f;
}
}
class CTCPhysicsControlled : public CTCPhysicsBase {
private:
    virtual void UpdateOnSurface(std::vector<CThing*>& things, C3DVector& pos);   // slot 97 0x00725290 (Ego_r.pdb, EAE)
public:
    virtual C2DBoxI GetPossibleCollidedWithArea() const;   // slot 98 (+0x188) Ego_r.pdb ?GetPossibleCollidedWithArea@CTCPhysicsControlled@@UBE?AVC2DBoxI@@XZ
private:
    void UpdateAdditionalImpulse();
};

void CTCPhysicsControlled::UpdateAdditionalImpulse()
{
    if (GetThingManager().IsNonScriptedEntitesPauseMode())
        return;
    if (GetThingManager().IsAllEntitesPauseMode())
        return;
    std::vector<CThingCreatureBase*> creatures;
    C2DBoxI area = GetPossibleCollidedWithArea();
    GetThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(area, CThingFilter_IsNot(*ParentThing), creatures);
    std::for_each(creatures.begin(), creatures.end(), CApplyAdditionalPlayerImpulseIfTooClose(Position, Radius, this));
    std::for_each(creatures.begin(), creatures.end(), CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature(*this));
}