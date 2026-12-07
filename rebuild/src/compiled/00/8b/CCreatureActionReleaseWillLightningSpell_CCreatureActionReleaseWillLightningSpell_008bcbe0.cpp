// CCreatureAction_ReleaseWillLightningSpell::CCreatureAction_ReleaseWillLightningSpell(CThingCreatureBase&) -- the out-of-line constructor:
//   CCombatActionBase(creature, 145, CSoundPair()), SetCombatAnimation("WILL_FINISH_LIGHTNING"), then the lightning def's EndHeroSound played on the
//   creature's sound player
// Leaf: ??0CCreatureAction_ReleaseWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BCBE0, 300 bytes, thiscall, `ret 4`; vtable 0x0127DDEC; "WILL_FINISH_LIGHTNING" @ 0x0127DF30.
// Name: Ego_r.pdb 0x008F5210 + FableWin.pdb 0x02A1ED30 ??0CCreatureAction_ReleaseWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z (public, user-declared).
// Callees: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z 0x00858030, CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0,
//   ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z 0x008574D0, CGameDefinitionManager::Get 0x0044C6B0,
//   CDefinitionManager::GetGlobalIndexFromClassIndex 0x009AD390, ??$GetDef@VCSpecialAbilitiesLightningSpellDef@@@CDefinitionManager@@... 0x007A35D0
//   (the folded GetDef<T> COMDAT, bound by the landed 0x008548B0), the TC map lower bound 0x0040F020, CDefStringTable::GetString 0x009D49B0 on
//   GDefStringTable 0x013CA828 (the inline CDefString -> CCharString conversion of the def's EndHeroSound (+0x118 retail)), CTCSoundPlayer::PlayAttachedCriteria 0x0066BD00.
// Port + respell (agent BEH50, 2026-12-07, run uWL; BEH49 lead): was the pointer form ??0CCreatureAction_ReleaseWillLightningSpell@@QAE@PAVCThingCreatureBase@@@Z
//   over row-local models with a same-TU strong GetDef stand-in. Now the PDB reference form on the shared headers:
//   engine/CCreatureAction_ReleaseWillLightningSpell.h (_VIRTUAL_MODEL + the new declaration-only _VM_CTOR) defined out of line.
//   GetDef is the shared template GetDef<T> with its body visible (FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY, __declspec(noinline), + the retail
//   re-reading SetDynamicCast), the uLS form (row 0x008BC8C0): retail's TU saw the template body, which is why VC7.1 keeps def.Object in ebx across the
//   calls after GetDef. The old same-TU strong stand-in ?GetDef@CDefinitionManager@@QBE_NJPAV?$CDefPointer@VCSpecialAbilitiesLightningSpellDef@@@@@Z
//   (auto_inline off, in no PDB set) is gone; the TU's pick-any GetDef<T> copy is the PDB template (pk_all vs 0x007A35D0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_RELEASEWILLLIGHTNINGSPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_RELEASEWILLLIGHTNINGSPELL_VM_CTOR
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CSpecialAbilitiesLightningSpellDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_ReleaseWillLightningSpell.h"

CCreatureAction_ReleaseWillLightningSpell::CCreatureAction_ReleaseWillLightningSpell(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 145, CSoundPair())
{
    {
        CCharString name("WILL_FINISH_LIGHTNING");
        SetCombatAnimation(name);
    }
    CDefPointer<const CSpecialAbilitiesLightningSpellDef> def;
    long index;
    {
        CCharString name("SPECIAL_ABILITIES_LIGHTNING_SPELL_DEF");
        index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(name, 1);
    }
    CGameDefinitionManager::Get().GetDef(index, &def);
    CTCSoundPlayer* sound;
    if (PCreature->GetTC(&sound))
        sound->PlayAttachedCriteria(def->EndHeroSound, false, false, false, -1);
}
