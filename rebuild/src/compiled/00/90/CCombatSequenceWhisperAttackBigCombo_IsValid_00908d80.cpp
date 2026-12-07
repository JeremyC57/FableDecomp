// CCombatSequenceWhisperAttackBigCombo::IsValid() const -- the sequence is valid unless the target is the hero (ThingTypeFlags bit 0x20, the CThingPlayerCreature type bit)
// Leaf: ?IsValid@CCombatSequenceWhisperAttackBigCombo@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00908D80, 14 bytes (`mov eax,[ecx+20h]; mov al,[eax+6Ch]; shr al,5; not al; and al,1; ret`).
//   Identity: slot 12 of vftable 0x01279DFC (RTTI .?AVCCombatSequenceWhisperAttackBigCombo@@ : CCombatSequenceBase); Ego_r.pdb 0x0092F2F0 + FableWin.pdb 0x02B43FC0.
// Port + respell (agent BEH49, 2026-12-07, run uWH): was the made-up free __fastcall ?CCombatSequenceWhisperAttackBigCombo_IsValid@@YIEPAUS@@@Z over row-local padded structs; now the
//   member on engine/CCombatSequenceWhisperAttackBigCombo.h (_VIRTUAL_MODEL, slot 12 already declared). The target is CCombatSequenceBase::Target (+0x20 retail, a reference)
//   read through the inline protected accessor GetTarget() (FableWin ?GetTarget@CCombatSequenceBase@@IBEABVCThingCreatureBase@@XZ 0x02A39400), and
//   the flag through the inline FableWin ?GetTypeFlags@CThing@@QBEKXZ (0x01900150) (ThingTypeFlags, +0x6C retail). No PDB set names a member for the 0x20
//   bit test (searched CThing / CThingCreatureBase / CThingPlayerCreature Is* and IsThingOfType spellings in all three sets), so it is the
//   GetTypeFlags() & 0x20 test the landed rows use. VC7.1 narrows it to the byte form only from the `if (..) return false; return true;`
//   spelling (`return !(..)` and `== 0` keep the dword load). The ??_G row of this class (this run) emits the vftable whose slot 12 this is.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCEWHISPERATTACKBIGCOMBO_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatSequenceWhisperAttackBigCombo.h"

bool CCombatSequenceWhisperAttackBigCombo::IsValid() const
{
    if (GetTarget().GetTypeFlags() & 0x20)
        return false;
    return true;
}
