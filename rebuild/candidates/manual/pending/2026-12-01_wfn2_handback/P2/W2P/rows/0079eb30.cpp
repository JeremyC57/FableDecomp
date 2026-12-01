// CTCPhysicalShieldSpell::FrameUpdate() -- per frame: count the duration down and redraw the shield unless paused; once the duration has run out, stop it being pausable and, when the fade-out timer expires, play the end sound and END effect and remove the shield component (0x93) from its owner
// Leaf: ?FrameUpdate@CTCPhysicalShieldSpell@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079EB30, 209 bytes (plain `ret`; PDB ?FrameUpdate@CTCPhysicalShieldSpell@@UAEXXZ).
// Pick-any: ?GetString@CDefString@@QBE?AVCCharString@@XZ (0x00415D70; the plain engine/CDefString.h inline body, selection Any) is emitted
//   identical to the owner row 0x00415D70 (objdump -dr md5 equal; pk_all EQ, leafref n reach n). The owner defines it NoDuplicates, so the
//   landing link gives LNK2005 on it (the class booked as NAME_FIXES_QUEUE land1120nf159 DEBT; EXTRA_RULES 2026-11-20: queue the owner
//   onto the header). Pending RN-W2B-2 (definer-link gate: 1 new duplicate).
// Callees: CTCPhysicalShieldSpell::PlayShieldEffects(CThingCreatureBase*) @ 0x0079E420, CDefStringTable::GetString(long) @ 0x009D49B0
//   on GDefStringTable @ 0x013CA828, PlaySound(const CCharString&, bool) @ 0x0079DE00 (PDB PlaySoundW), CCharString(const char*,
//   long) @ 0x0099EBF0, ~CCharString @ 0x0099EAE0, PlayEffect @ 0x0079DEB0, CThing::RemoveTC(long) @ 0x004C9840.
// Layout: Ego_r.pdb CTCPhysicalShieldSpell (PDef +0x0c, CurShieldFadeOutTimer +0x18, DurationTimer +0x1c, Pausable/Paused
//   +0x44/+0x45); the def's EndSound CDefString at +0x60 (PDB +0x64, def bodies sit 4 bytes low); CThing +0x10 type byte (2 = player).
// Shape: the tail is the landed CancelMove 0x0079E300 verbatim (sound string in its own block, the "" type string declared
//   before the "END" bone name so it sits one word higher, both destroyed before RemoveTC); the owner is read once into edi at entry.
// Port (WN2B, wfn2 2026-12-01; co-binder of 0x0079E300 for T3 nf307 0x0079DEB0): the row-local CTCPhysicalShieldSpell /
//   CSpecialAbilitiesPhysicalShieldDef / CDefStringTable models replaced by engine/CTCPhysicalShieldSpell.h (FABLE_RETAIL_BRIAR_ROSE, both
//   PDBs, sizeof 84) and the retail engine/CSpecialAbilitiesPhysicalShieldDef.h (PASS26: EndSound, the CDefString at +0x60), as the
//   landed CancelMove 0x0079E300. The self is the header's virtual ?FrameUpdate@CTCPhysicalShieldSpell@@UAEXXZ (Ego_r.pdb / FableWin.pdb;
//   was the non-virtual stand-in ?FrameUpdate@CTCPhysicalShieldSpell@@QAEXXZ), PlayEffect the protected PDB member
//   ?PlayEffect@CTCPhysicalShieldSpell@@IAEXPAV?$CIntelligentPointer@VCThing@@@@ABVCCharString@@1PAVCThingCreatureBase@@J@Z (was the public
//   stand-in ?PlayEffect@CTCPhysicalShieldSpell@@QAEXJABVCCharString@@0PAVCThing@@J@Z), and the end sound the inline CDefString::GetString.
#define FABLE_RETAIL_BRIAR_ROSE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PHYSICAL_SHIELD_EFFECT_PASS26
#include "engine/CThingCreatureBase.h"
#include "engine/CSpecialAbilitiesPhysicalShieldDef.h"
#include "engine/CTCPhysicalShieldSpell.h"

void CTCPhysicalShieldSpell::FrameUpdate()
{
    CThing* owner = ParentThing;
    if (!Paused) {
        if (DurationTimer > 0)
            --DurationTimer;
        PlayShieldEffects((CThingCreatureBase*)owner);
    }
    if (DurationTimer == 0) {
        Pausable = false;
        if (--CurShieldFadeOutTimer <= 0) {
            {
                CCharString sound = PDef->EndSound.GetString();
                PlaySoundW(sound, owner->GetType() == 2);
            }
            {
                CCharString type("", -1);
                CCharString boneName("END", -1);
                PlayEffect(0, boneName, type, (CThingCreatureBase*)owner, 8);
            }
            owner->RemoveTC((ETCInterfaceType)(0x93));
        }
    }
}