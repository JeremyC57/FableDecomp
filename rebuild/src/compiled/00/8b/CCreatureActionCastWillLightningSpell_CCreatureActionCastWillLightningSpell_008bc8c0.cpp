// CCreatureAction_CastWillLightningSpell::CCreatureAction_CastWillLightningSpell(CThingCreatureBase&, long, float) -- the out-of-line constructor:
//   CCombatActionBase(creature, 150, CSoundPair()), Level / Secs, SetCombatAnimation("WILL_CAST_LIGHTNING"), then the lightning def's InitSound
//   played on the creature's sound player
// Leaf: ??0CCreatureAction_CastWillLightningSpell@@QAE@AAVCThingCreatureBase@@JM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BC8C0, 318 bytes, thiscall, `ret 0Ch`; vtable 0x0127DB2C.
// Name: Ego_r.pdb 0x008F4EC0 + FableWin.pdb 0x02A1DF90 ??0CCreatureAction_CastWillLightningSpell@@QAE@AAVCThingCreatureBase@@JM@Z (public, user-declared).
// Callees: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z 0x00858030, CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0,
//   ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z 0x008574D0, CGameDefinitionManager::Get 0x0044C6B0,
//   CDefinitionManager::GetGlobalIndexFromClassIndex 0x009AD390, ??$GetDef@VCSpecialAbilitiesLightningSpellDef@@@CDefinitionManager@@... 0x007A35D0
//   (the folded GetDef<T> COMDAT, bound by the landed 0x008548B0), the TC map lower bound 0x0040F020, CDefStringTable::GetString 0x009D49B0 on
//   GDefStringTable 0x013CA828 (the inline CDefString -> CCharString conversion of InitSound, +0x110 retail), CTCSoundPlayer::PlayAttachedCriteria 0x0066BD00.
// Port + respell (agent BEH49, 2026-12-07, run uLS): was the pointer form ??0CCreatureAction_CastWillLightningSpell@@QAE@PAVCThingCreatureBase@@JJ@Z over
//   row-local CCombatActionBase / CThing / CDefPointer / CDefinitionManager models, with a same-TU strong stand-in body of GetDef under auto_inline(off)
//   (?GetDef@CDefinitionManager@@QBE_NJPAV?$CDefPointer@VCSpecialAbilitiesLightningSpellDef@@@@@Z, in no PDB set). Now the PDB reference form on the
//   shared headers (engine/CCreatureAction_CastWillLightningSpell.h _VIRTUAL_MODEL + the new _VM_CTOR) defined out of line, and GetDef is the shared
//   template GetDef<T> with its body visible (FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY, __declspec(noinline), + the retail re-reading
//   SetDynamicCast, as the witness 0x008548B0). Retail's TU saw the template body: that is why VC7.1 keeps def.Object in ebx across the calls after
//   GetDef (a declaration-only GetDef re-reads it after every call; trial in NOTES). The TU's pick-any GetDef<T> copy is pk_all EQ to 0x007A35D0 (108 bytes; run evidence/pk_eq_lines.tsv).
//   The callers already bind this spelling (0x00909140; landing beh47 ruling 2: split_fixable until this port).
#include "fable_compiler.h"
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
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLLIGHTNINGSPELL_VM_CTOR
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

CCreatureAction_CastWillLightningSpell::CCreatureAction_CastWillLightningSpell(CThingCreatureBase& creature, long level, float secs)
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
}
