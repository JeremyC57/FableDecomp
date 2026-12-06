// CThingCreatureBase::OnCollision(ECollideType collide_type, const C3DVector& pos, const C3DVector& normal, CThing* thing) -- base game-object collision handling; a creature in mode 0x42 hitting a surface that is not floor-like (normal . up < 0.866) gets knocked down; then (both alive) the creature's hit-on-collision component handles the hit
// Leaf: ?OnCollision@CThingCreatureBase@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00667310, 307 bytes (+13 int3), `ret 10h`. CThingCreatureBase vtable 0x0125AC0C slot 41.
// Callees: CThingGameObject::OnCollision @ 0x00839080, CInterfaceMap::LowerBound const @ 0x004365B0 / non-const @ 0x0040F020,
//   CTCCreatureModeManager::GetCurrentMode @ 0x0073A6E0 (manifest "CPixelShader::CountReferences" is propagated; see
//   labels_chunk196_corrections), the mode's virtual slot 1 (its type), the CCombatAction_GenericStrikeResponseKnockdown
//   ctor @ 0x008679C0, CThingCreatureBase::SetCurrentAction @ 0x006644F0, ~CBaseIntelligentPointer @ 0x00A01C10,
//   ~CCharString @ 0x0099EAE0, ~CCombatActionBase @ 0x0062E900, CTCHitOnCollision::OnCollision @ 0x007C81F0.
//   Float pool: 0.0f @ 0x0122DEDC, 0.866f @ 0x0125B168.
// Layout: retail CThing (HEAD local model, now the shared headers; as in the landed sibling CThingAICreature::OnCollision 0x00832840): interface bitset
//   +0x20 (TC 0x31 = word +0x24 bit 17, TC 0xC8 = word +0x38 bit 8), CVectorMap +0x44, Dead = +0x91 bit 0. The knockdown
//   action is a local model: retail CCombatActionBase is 0x114 bytes, then AnimName (CCharString) +0x114 and PThingThatHit
//   (CIntelligentPointer) +0x118 (the PDB's base is 0x18 bytes larger); 0x13c bytes in all (the PDB packs DirectionOfHit unaligned after GotPointOfHit).
// Shape: the mode test and the knockdown live inside HasTC(0x31) with the const GetTC; the slope test is an inline dot
//   product with the constant up vector (the compiler keeps (Y + X) * 0 + Z); the knockdown action is a temporary passed
//   straight to SetCurrentAction, destroyed by its implicit (inline) destructor.
// Name fix (agentNF6 2026-11-10): CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 is ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ (Ego_r.pdb / FableWin.pdb; engine/CTCCreatureModeManager.h): const, returns a reference to the nested CTCCreatureModeManager::CModeBase.
// Agent BEH17 (2026-12-06), slot-41 unit (port, R522-7): the self is the PDB virtual
//   ?OnCollision@CThingCreatureBase@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z (Ego_r 0x00544410 / FableWin 0x01D8EC80); retail
//   CThingCreatureBase vftable 0x0125AC0C slot 41 = 0x00667310 (RTTI). Every local model is replaced by the shared headers:
//   engine/CThingCreatureBase.h (new add-only FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION; SetCurrentAction 0x006644F0),
//   engine/CThingGameObject.h (_ONCOLLISION: the callee binds the 0x00839080 self of this unit), engine/CThing.h (_GETTC_EXPANDED:
//   the const PeekTC of TCI_ENTITY_MODE_MANAGER 49 through LowerBound const 0x004365B0, the GetTC of TCI_HIT_ON_COLLISION 200 through
//   0x0040F020), engine/CTCCreatureModeManager.h (GetCurrentMode const 0x0073A6E0, CModeBase::GetType slot 1),
//   engine/CCombatAction_GenericStrikeResponseKnockdown.h (ctor 0x008679C0; _IMPLICIT_DTOR: the temporary's inline destructor) and
//   engine/CTCHitOnCollision.h (the callee 0x007C81F0 now binds the PDB ?OnCollision@CTCHitOnCollision@@QAEXABVC3DVector@@0AAVCThing@@@Z,
//   Ego_r 0x007C6EA0 / FableWin 0x0271E7A0, in place of the made-up pointer spelling: TABLE_CHANGES).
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
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN
#define FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/ECollideType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCHitOnCollision.h"
#include "engine/CCombatAction_GenericStrikeResponseKnockdown.h"

void CThingCreatureBase::OnCollision(ECollideType collide_type, const C3DVector& pos, const C3DVector& normal, CThing* thing)
{
    CThingGameObject::OnCollision(collide_type, pos, normal, thing);
    const CTCCreatureModeManager* mode_manager;
    if (PeekTC(&mode_manager)) {
        if (mode_manager->GetCurrentMode().GetType() == 0x42
            && normal.Dot(C3DVector(0.0f, 0.0f, 1.0f)) < 0.866f)
            SetCurrentAction(CCombatAction_GenericStrikeResponseKnockdown(*this, thing, pos, normal));
    }
    CTCHitOnCollision* hit_on_collision;
    if (!Dead && thing && !thing->IsDead() && GetTC(TCI_HIT_ON_COLLISION, &hit_on_collision))
        hit_on_collision->OnCollision(pos, normal, *thing);
}
