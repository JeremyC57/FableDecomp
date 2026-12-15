// CGameScriptInterface::SetCreatureBrain(const CScriptThing& creature, const CCharString& brainName) const -- script call: looks the brain def up by name and installs it on the creature (thing type 1) through CThingAICreature::SetNewBrain
// Leaf: ?SetCreatureBrain@CGameScriptInterface@@UBEXABVCScriptThing@@ABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x00894B90, 95 bytes, thiscall `ret 8`.
// Identity (proven): retail CGameScriptInterface vtable 0x01260F0C slot 589 holds this body; slot 589 is
//   ?SetCreatureBrain@CGameScriptInterface@@UBEXABVCScriptThing@@ABVCCharString@@@Z (ghidra_out/cgsi_slots_aligned.tsv).
// Body: CDefPointer<const CBrainDef> brain (null); if DefinitionManager (+0x10)->GetDef<CBrainDef>(brainName, &brain)
//   (0x006D3E80): t = creature.GetPThing() (CScriptThing slot 11); if t and its type byte (+0x10) is 1:
//   ((CThingAICreature*)t)->SetNewBrain(brain) (0x00833010, the def pointer copied into its stack slot with an add-ref);
//   then ~brain (release at +4, the def's virtual slot 1 at zero).
// Callee names (PDB, both sets): 0x006D3E80 ??$GetDef@VCBrainDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCBrainDef@@@@@Z
//   (the manifest's GetDef<CHeroPostcardGeneratorDef> is a propagated label: the def pointer feeds SetNewBrain), 0x00833010
//   ?SetNewBrain@CThingAICreature@@QAEXV?$CDefPointer@$$CBVCBrainDef@@@@@Z. The thing-type byte value 1 is not named in
//   the name sets (descriptive comparison).
// Family (c) (PLAN3 S2_FC5): the def side comes from the shared headers (was a local CBrainDef / CDefPointer / CDefinitionManager model and a
//   same-TU stand-in GetDef body over the made-up FindDef_SetCreatureBrain_StandIn callee, which defined the PDB-named pick-any COMDAT
//   ??$GetDef@VCBrainDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCBrainDef@@@@@Z with 33 fake bytes). The visible
//   noinline GETDEF_NAME_BODY in its ORIGINAL_PASS26 form (`def.Get()` test, SetDynamicCast on a hit) with the REREAD SetDynamicCast compiles to
//   the home 0x006D3E80's 104 B copy (112 B without REREAD).
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
class CBrainDef : public CDefClassBase { };                     // Ego_r.pdb CBrainDef : CParentDefClassBase (no member read here)
class CThing {
public:
    unsigned char _pad00[0x10];
    unsigned char Type;                                  // +0x10 (1 here: an AI creature)
};
class CThingAICreature : public CThing {
public:
    void SetNewBrain(CDefPointer<const CBrainDef> brain);   // 0x00833010
};
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
void CGameScriptInterface::SetCreatureBrain(const CScriptThing& creature, const CCharString& brainName) const
{
    CDefPointer<const CBrainDef> brain;
    if (DefinitionManager->GetDef(brainName, &brain))
    {
        CThing* t = creature.GetPThing();
        if (t && t->Type == 1)
            static_cast<CThingAICreature*>(t)->SetNewBrain(brain);
    }
}