// NThingShot::CTCShotDefinitionDrainLife::UpdateCollision(bool* finished) -- base collision update; a drain-life shot that hit its (alive) target heals it by AmountToHeal and ends; a hit on anything else clears the collision type and keeps going; a dead target ends the shot. Ending kills the soul effect.
// Leaf: UpdateCollision
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90). Spellings unified: 004cc340: ??$IS_THING_ALIVE@UCBaseIntelligentPointer@@@@YI_NABUCBaseIntelligentPointer@@@Z -> ??$IS_THING_ALIVE@VCBaseIntelligentPointer@@@@YI_NABVCBaseIntelligentPointer@@@Z
// Retail: Fable.exe 0x007BDAC7, 157 bytes (`ret 4`; size TU with frame: optimize("y", off) + ("s", on)).
// Callees: CTCShotDefinitionBase::UpdateCollision(bool*) @ 0x007BFE30, CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
// IS_THING_ALIVE<CThing*> @ 0x00436380 (target) and IS_THING_ALIVE<const CThing*> @ 0x0040DCE0 (hit; out-of-line `__fastcall`
// templates taking the pointer by reference; both labelled "<CThingBuilding*>" in the manifest),
// IS_THING_ALIVE<CIntelligentPointer<CThing>> @ 0x004CC340, CThing::Kill(bool) @ 0x004C9B80, the hit thing's virtual
// slot 59 (+0xEC, heal(float amount, bool)).
// Layout: retail CTCShotDefinitionBase sits 4 bytes below the PDB after HitThingsList: PTargetThing +0x20,
// PBestCollisionThing +0x88, BestCollisionType +0x90; retail CTCShotDefinitionDrainLife: AmountToHeal +0xA4,
// PSoulEffect +0xAC (PDB 0xA8 / 0xB0). CThing flag byte +0x6C bit 1 (can be healed).
// Shape: the target is an address-taken local (homed in the dead argument slot); the hit thing stays in edi and a
// named `const CThing*` copy (stored at [ebp-4] right after the fetch) is what IS_THING_ALIVE<const CThing*> gets;
// an if / else-if / else chain with the soul-kill + `*finished = true` tail written in both of the first two arms (VC
// cross-jumps the second copy back into the first, so the dead-target arm is laid first and the heal arm jumps back);
// `BestCollisionType = 0` is the size TU's `and dword ptr [m],0`.
// Naming (NF191, 2026-11-20, q4492): PSoulEffect is the shared CIntelligentPointer<CThing> (engine/CIntelligentPointer.h; Ego_r.pdb
//   member type) instead of the bare CBaseIntelligentPointer, so its liveness test binds the FableWin.pdb instance
//   ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThing@@@@@@YI_NABV?$CIntelligentPointer@VCThing@@@@@Z (0x004CC340; was the stand-in
//   ??$IS_THING_ALIVE@VCBaseIntelligentPointer@@@@YI_NABVCBaseIntelligentPointer@@@Z). q4522: the hit test takes a CThing* copy
//   (T = CThing*) and binds FableWin.pdb ??$IS_THING_ALIVE@PAVCThing@@@@YI_NABQAVCThing@@@Z at 0x0040DCE0 (was the landed fitted
//   `const CThing* constHit` with IS_THING_ALIVE<const CThing*>, which bound the PBV instance, retail 0x00436380, at 0x0040DCE0).
// NF196 (2026-11-20, q6447): the target test calls IS_THING_ALIVE<const CThing*> (0x00436380 is that instance: FableWin.pdb 0x01AE3C10
//   ??$IS_THING_ALIVE@PBVCThing@@@@YI_NABQBVCThing@@@Z; this function calls both instances, PAV 0x0040DCE0 and PBV 0x00436380): the target
//   local is a const CThing*; was the renamed template ??$IS_THING_ALIVE_00436380@PAVCThing@@@@YI_NABQAVCThing@@@Z on a CThing* local.
// Inferred: the copy local `hitThing` (the landed form had the same copy as `constHit`): passing `hit` itself by reference takes its
//   address and gives DIFFER(159v159) (graded); with the copy the row is RELOCATION_MATCH. Other row-local models unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#include "engine/CThing.h"
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);
namespace NThingShot {
void CTCShotDefinitionDrainLife::UpdateCollision(bool& finishedRef)
{ bool* finished = &finishedRef;
    CTCShotDefinitionBase::UpdateCollision(*finished);
    const CThing* target = ((CThing*)PTargetThing.GetPItem());
    CThing* hit = ((CThing*)PBestCollisionThing.GetPItem());
    CThing* hitThing = hit;
    if (!IS_THING_ALIVE(target)) {
        if (IS_THING_ALIVE(PSoulEffect))
            ((CThing*)PSoulEffect.GetPItem())->Kill(true);
        *finished = true;
    } else if (hit == target) {
        if (IS_THING_ALIVE(hitThing) && (hit->m_flags6c & 2))
            hit->Heal(AmountToHeal, true);
        if (IS_THING_ALIVE(PSoulEffect))
            ((CThing*)PSoulEffect.GetPItem())->Kill(true);
        *finished = true;
    } else {
        BestCollisionType = 0;
        *finished = false;
    }
}
}
