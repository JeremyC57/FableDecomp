#ifndef FABLE_ENGINE_NGLOBALCONSOLE_H
#define FABLE_ENGINE_NGLOBALCONSOLE_H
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
