// CTCPhysicalShieldSpell::CancelMove() -- play the def's cancel sound (player-flagged for a player owner), play the "END" effect on the owner, stop being pausable and remove the shield component (0x93) from the owner
// Leaf: ?CancelMove@CTCPhysicalShieldSpell@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079E300, 155 bytes.
// Pick-any: ?GetString@CDefString@@QBE?AVCCharString@@XZ (0x00415D70; the plain engine/CDefString.h inline body, selection Any) is emitted
//   identical to the owner row 0x00415D70 (objdump -dr md5 equal; pk_all EQ, leafref n reach n). The owner defines it NoDuplicates, so the
//   landing link gives LNK2005 on it (the class booked as NAME_FIXES_QUEUE land1120nf159 DEBT; EXTRA_RULES 2026-11-20: queue the owner
//   onto the header). Pending RN-W2B-2 (definer-link gate: 1 new duplicate).
// Callees: CDefStringTable::GetString(long) @ 0x009D49B0 on GDefStringTable 0x013CA828 (the inline CDefString::GetString of the def's
//   EndSound), CTCPhysicalShieldSpell::PlaySoundW(const CCharString&, bool) @ 0x0079DE00, CCharString::~CCharString @ 0x0099EAE0,
//   CCharString::CCharString(const char*, long) @ 0x0099EBF0, CTCPhysicalShieldSpell::PlayEffect @ 0x0079DEB0, CThing::RemoveTC(long)
//   @ 0x004C9840.
// Port (WN2B, wfn2 2026-12-01; T3 nf307 0x0079DEB0): the row-local CTCPhysicalShieldSpell / CSpecialAbilitiesPhysicalShieldDef /
//   CDefStringTable models replaced by engine/CTCPhysicalShieldSpell.h (FABLE_RETAIL_BRIAR_ROSE, both PDBs, sizeof 84) and the retail
//   engine/CSpecialAbilitiesPhysicalShieldDef.h (PASS26: EndSound, the CDefString at +0x60). PlayEffect is the protected PDB member
//   ?PlayEffect@CTCPhysicalShieldSpell@@IAEXPAV?$CIntelligentPointer@VCThing@@@@ABVCCharString@@1PAVCThingCreatureBase@@J@Z (was the
//   public stand-in ?PlayEffect@CTCPhysicalShieldSpell@@QAEXJABVCCharString@@0PAVCThing@@J@Z): the first argument is a null
//   CIntelligentPointer<CThing>* and the owner goes as a CThingCreatureBase*.
// Shape: the owner is a named local read first (edi); the sound string is a named local in its own block; the two effect strings
//   ("" @ 0x0122D70E and "END" @ 0x01239B74) are named locals in a block, built before the argument pushes and destroyed in
//   reverse order before the Pausable store.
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

void CTCPhysicalShieldSpell::CancelMove()
{
    CThing* owner = ParentThing;
    {
        CCharString sound = PDef->EndSound.GetString();
        PlaySoundW(sound, owner->GetType() == 2);
    }
    {
        CCharString type("", -1);
        CCharString boneName("END", -1);
        PlayEffect(0, boneName, type, (CThingCreatureBase*)owner, 8);
    }
    Pausable = false;
    owner->RemoveTC((ETCInterfaceType)(0x93));
}
