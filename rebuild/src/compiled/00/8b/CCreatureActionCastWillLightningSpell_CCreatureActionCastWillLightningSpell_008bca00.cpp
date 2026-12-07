// CCreatureAction_CastWillLightningSpell::CCreatureAction_CastWillLightningSpell(CThingCreatureBase&, long, float, CThing&) -- the out-of-line constructor:
//   CCombatActionBase(creature, 150, CSoundPair()), Level / Secs, SetCombatAnimation("WILL_CAST_LIGHTNING"), the lightning def's InitSound played on the
//   creature's sound player, then the base target pointer assigned from a CIntelligentPointer<CThing> temporary
// Leaf: ??0CCreatureAction_CastWillLightningSpell@@QAE@AAVCThingCreatureBase@@JMAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BCA00, 381 bytes, thiscall, `ret 10h`; vtable 0x0127DB2C.
// Name: Ego_r.pdb 0x008F5020 + FableWin.pdb 0x02A1E410 ??0CCreatureAction_CastWillLightningSpell@@QAE@AAVCThingCreatureBase@@JMAAVCThing@@@Z (public, user-declared).
// Callees: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z 0x00858030, CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0,
//   ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z 0x008574D0, CGameDefinitionManager::Get 0x0044C6B0,
//   CDefinitionManager::GetGlobalIndexFromClassIndex 0x009AD390, ??$GetDef@VCSpecialAbilitiesLightningSpellDef@@@CDefinitionManager@@... 0x007A35D0
//   (the folded GetDef<T> COMDAT, bound by the landed 0x008548B0), the TC map lower bound 0x0040F020, CDefStringTable::GetString 0x009D49B0 on
//   GDefStringTable 0x013CA828 (the inline CDefString -> CCharString conversion of the def's InitSound (+0x110 retail)), CTCSoundPlayer::PlayAttachedCriteria 0x0066BD00,
//   CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 / GetPItem 0x00A01B50 / dtor 0x00A01C10 (the temporary's vtable CIntelligentPointer<CThing> 0x01238C6C).
// Port + respell (agent BEH50, 2026-12-07, run uWL; BEH49 lead): was the pointer form ??0CCreatureAction_CastWillLightningSpell@@QAE@PAVCThingCreatureBase@@JJPAVCThing@@@Z
//   over row-local models with a same-TU strong GetDef stand-in. Now the PDB reference form on the shared headers: engine/CCreatureAction_CastWillLightningSpell.h
//   (_VIRTUAL_MODEL + the new declaration-only _VM_CTORS) defined out of line; the target assignment is CIntelligentPointer.h's FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
//   (the inline assignment, GetPItem then SetPItem), as the landed CastWillEnflameSpell ctor 0x008BB500.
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
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLLIGHTNINGSPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLLIGHTNINGSPELL_VM_CTORS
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
#include "engine/CCreatureAction_CastWillLightningSpell.h"

CCreatureAction_CastWillLightningSpell::CCreatureAction_CastWillLightningSpell(CThingCreatureBase& creature, long level, float secs, CThing& target)
    : CCombatActionBase(creature, 150, CSoundPair())
    , Level(level)
    , Secs(secs)
{
    {
        CCharString name("WILL_CAST_LIGHTNING");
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
        sound->PlayAttachedCriteria(def->InitSound, false, false, false, -1);
    PTarget = CIntelligentPointer<CThing>(&target);
}
