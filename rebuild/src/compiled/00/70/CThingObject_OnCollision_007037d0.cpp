// CThingObject::OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* other) -- after the game-object handler, a breakable object hit hard enough (or by a flagged thing) is killed and spawns its def's debris thing
// Leaf: ?OnCollision@CThingObject@@MAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local stand-in map class (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 004365b0: ?LowerBound@CInterfaceMap@@QBEPBUSEntry@1@ABJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007037D0, length 247 bytes (+ int3 padding), `ret 10h`.
// Callees: CThingGameObject::OnCollision @ 0x00839080 (landed), CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const
// @ 0x004365B0 (the inlined GetTC of kind 0x47 = bit 7 of CThing+0x28), CThing virtual slot 54 (+0xd8, bool),
// CThing::Kill(bool) @ 0x004C9B80, CDefClassBase::GetSubDef<CCarryableDef> const @ 0x005CC10E on the base def (+0x70; agentNF25b:
// the body pushes the 'CCarryableDef' literal, so the sub-def is the carryable def and +0x34 its Ego_r OnKillFX, not a made-up
// CDebrisDef::DebrisThingDef; engine/CDefClassBase_GetSubDef.h under the per-TU no-inline opt-in),
// CThing::GetPos() const @ 0x004C73D0, the thing factory @ 0x006E0880 (`__fastcall`, (long, const C3DVector*, bool)
// as the landed CTCResurrectionItem::OnItemUsed 0x007F04C0), the sub-def's virtual slot 1 (destroy) on the last release.
// Layout (retail CThing; HEAD local model, now the shared headers, agent BEH17): component bits +0x20, interface map +0x44, the other thing's component +0x60
// (flag bit 0 of +0x3c), PBaseDef +0x70, Dead bit +0x91; the kind-0x47 component's +0x0c byte and +0x10 word.
// Shape: the component is preloaded with zero (`T* tc = 0; if (HasTC) tc = GetTC;`, the lookup key homed in the dead
// `normal` slot) and the ternary entry pick; the sub-def is a zeroed CDefPointer homed in the dead `other` slot and
// released through the short DecRefToZero form.
// Agent BEH17 (2026-12-06), slot-41 unit (port, R522-7): the self is the PDB protected virtual
//   ?OnCollision@CThingObject@@MAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z (Ego_r 0x005527A0 / FableWin 0x01D86230); retail
//   CThingObject vftable 0x01264DCC slot 41 = 0x007037D0 (RTTI). The local CThing / CThingGameObject / CThingObject models and the
//   two component stand-ins are replaced by the shared headers: engine/CThingObject.h (new add-only FABLE_RETAIL_CTHINGOBJECT_ONCOLLISION),
//   engine/CThingGameObject.h (FABLE_RETAIL_CTHINGGAMEOBJECT_ONCOLLISION: the callee binds the 0x00839080 self of this unit),
//   engine/CThingPhysical.h (_ORIGINAL_VTABLE slot 54 = IsFragile, `call [edx+0D8h]`; the old local name IsBreakable was made up:
//   CThingObject slot 54 is 0x00703000), engine/CThing.h (_GETTC_EXPANDED const PeekTC: LowerBound const 0x004365B0, Kill, GetPos,
//   PhysicsTC +0x60), engine/CTCCarryable.h (TCI_CARRYABLE 71; ForceFragility +0x0c, IsCarried() = PCarryingTC +0x10 under
//   _ISCARRIED; Ego_r CTCCarryable) and engine/CTCPhysicsBase.h (IsMoving(): Moving, bit 0 of +0x3c; Ego_r CTCPhysicsBase).
//   CTCDParticleEmitter::Create stays a local declaration (the full engine/CTCDParticleEmitter.h form is not needed here).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONCOLLISION
#define FABLE_RETAIL_CTHINGOBJECT_ONCOLLISION
#define FABLE_RETAIL_CTCCARRYABLE_ISCARRIED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCPHYSICSBASE_MOVE_ACCESSORS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCARRYABLEDEF
#define FABLE_RETAIL_CCARRYABLEDEF_ONKILLFX   // hdr overlay (agentNF25b)
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE   // agentNF25b: the GetSubDef<CCarryableDef> template body (0x005CC10E) kept out of line, visible to the TU
#include "fable_string.h"
#include "engine/ECollideType.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingObject.h"
#include "engine/CTCCarryable.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCarryableDef.h"
#define FABLE_RETAIL_CCARRYABLEDEF_OWNER_PASS33   // PLAN3 N2 size-mode opt-in: the GetSubDef<CCarryableDef> pick-any copy takes the home 0x005CC10E's size-mode body (162 B; was the /O2 182 B body)
#include "engine/CDefClassBase_GetSubDef.h"

class CTCDParticleEmitter { public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
};

void CThingObject::OnCollision(ECollideType collide_type, const C3DVector& pos, const C3DVector& normal, CThing* thing)
{
    if (Dead)
        return;
    CThingGameObject::OnCollision(collide_type, pos, normal, thing);
    const CTCCarryable* carryable = 0;
    bool carried;
    if (PeekTC(&carryable) && carryable->IsCarried())
        carried = true;
    else
        carried = false;
    if (!IsFragile() && !(carryable && carryable->ForceFragility))
        return;
    if (carried)
        return;
    if (collide_type == COLLIDE_TYPE_THING_SOLID) {
        if (thing->GetPhysicsTC()->IsMoving())
            return;
        Kill(true);
    } else if (collide_type == COLLIDE_TYPE_MAP)
        Kill(true);
    else
        return;
    CDefPointer<const CCarryableDef> def;
    if (PBaseDef->GetSubDef(&def) && def->OnKillFX)
        CTCDParticleEmitter::Create(def->OnKillFX, *(&GetPos()), false);
}
