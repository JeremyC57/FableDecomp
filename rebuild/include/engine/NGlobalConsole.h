#ifndef FABLE_ENGINE_NGLOBALCONSOLE_H
#define FABLE_ENGINE_NGLOBALCONSOLE_H
#ifdef FABLE_RETAIL_COMBAT_WEAPON_TRAIL_EXTENSION_PASS32
// Both donor PDBs name this bool. FableWin reads it at the start of the trail extension.
namespace NGlobalConsole { extern bool GEnableCombatWeaponTrailExtension; }
#endif
#ifdef FABLE_RETAIL_GLOBALCONSOLE_ABILITY_PASS32
#include "fable_compiler.h"
#include "engine/EHeroAbility.h"
class CCharString;
namespace NGlobalConsole {
 EHeroAbility FABLE_FASTCALL GetAbilityEnumFromString(const CCharString& abilname);
}
#endif
#ifdef FABLE_RETAIL_CREATE_SHOT_PASS32
// FableWin CreateShot reads 04A40A20, public 0004:2592. Retail reads 0137573F.
namespace NGlobalConsole { extern bool GEnableShots; }
#endif
#ifdef FABLE_RETAIL_TALK_SPEECH_CONSOLE_PASS32
// Both original PDBs publish the adjacent flags. FableWin 023E6DE0 reads 04ABD0A7 and 04ABD0A8.
namespace NGlobalConsole {
extern bool DebugTalkUseEmoteIconText;
extern bool ForceSynchronousTextLoading;
}
#endif
#ifdef FABLE_RETAIL_WORLD_PREPARE_PRIMITIVES_PASS32
// FableWin 01B40536 directly reads the PUB at 04A409DC. Retail reads 013756EC.
namespace NGlobalConsole { extern bool PrepareParticlePrimitives; }
#endif
#ifdef FABLE_RETAIL_NGLOBALCONSOLE_USEPCPROJECTILEWEAPONTHIRDPERSONAIMINGMODE
// Ego_d PUB32. CWorld::EAUseProjectileWeaponThirdPerson reads this flag at 0x01375751.
namespace NGlobalConsole { extern bool GUsePCProjectileWeaponThirdPersonAimingMode; }
#endif
#ifdef FABLE_RETAIL_PROCESS_ROLLING_PASS30
namespace NGlobalConsole { extern bool GCheatModeEnableDoubleTapRoll; }
#endif
#ifdef FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
namespace NGlobalConsole { extern bool GTargetingFugitiveMakeThingsEnemies; }
#endif
#ifdef FABLE_RETAIL_POST_DEED_PASS29
// Both PDBs publish the namespace bool. PostDeed reads its byte at 0x01375740.
namespace NGlobalConsole { extern bool GEnableTutorials; }
#endif
#ifdef FABLE_RETAIL_EXPRESSION_INIT_PASS29
namespace NGlobalConsole { extern bool DebugExpressionsUseSpriteOverrideText; }
#endif
#ifdef FABLE_RETAIL_GLOBAL_CONSOLE_COMMANDS_PASS32
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CGenericVar;
class CCharString;
namespace NGlobalConsole {
    extern CCharString GConsoleDebugString;
    void FABLE_FASTCALL ConsoleSetConsoleDebugString(const std::vector<CGenericVar>& args);
    void FABLE_FASTCALL ConsoleSetControlScheme(const std::vector<CGenericVar>& args);
}
#endif
#ifdef FABLE_RETAIL_NGLOBALCONSOLE_CONSOLEACTIVATEQUEST
// Opt-in (agent DEF, 2026-12-06, row 0x00419CE0): Ego_r.pdb 0x00418A70 + FableWin.pdb 0x018BEF40
// ?ConsoleActivateQuest@NGlobalConsole@@YIXABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z (global_console.obj), the
// "ActivateQuest" console command NGlobalConsole::Initialise 0x00419D90 registers (reloc_bindings.tsv). Declaration only.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CGenericVar;
namespace NGlobalConsole { void FABLE_FASTCALL ConsoleActivateQuest(const std::vector<CGenericVar>& args); }   // 0x00419CE0
#endif
#endif
