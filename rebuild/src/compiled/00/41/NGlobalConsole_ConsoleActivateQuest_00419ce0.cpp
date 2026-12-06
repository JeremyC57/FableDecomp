// NGlobalConsole::ConsoleActivateQuest(const std::vector<CGenericVar>& args) -- console command "ActivateQuest <name>": unless the editor
//   is active, activate the named quest through the world's game-script interface
// Leaf: ?ConsoleActivateQuest@NGlobalConsole@@YIXABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00419CE0, 80 bytes, __fastcall (args in ecx), plain `ret`: CMainGameComponent::IsEditorActive (virtual
//   slot 9, `call [eax+24h]` on the singleton word 0x013B86A0), the quest name default-constructed (0x0099E4B0) and assigned from
//   args[0].ValString (+8; CCharString::operator= 0x0099EFB0), then CGameScriptInterface::ActivateQuest (virtual slot 276, `call [edx+450h]`)
//   on PMainGameComponent->PWorld (+0x24)->PGameScriptInterface (+0x38), re-reading the singleton word; the name's dtor 0x0099EAE0.
// Identity: Ego_r.pdb 0x00418A70 (84 bytes, global_console.obj) + FableWin.pdb 0x018BEF40 (leaf above); NGlobalConsole::Initialise 0x00419D90
//   registers it (reloc_bindings.tsv binds this spelling there).
// Model: engine/NGlobalConsole.h (new add-only _CONSOLEACTIVATEQUEST: the declaration), engine/CGenericVar.h (new add-only
//   _GET_CHARSTRING: FableWin.pdb's inline Get(CCharString&), one PDB), engine/CMainGameComponent.h (_EDITOR: IsEditorActive slot 9;
//   _GETWORLD), engine/CWorld.h (_GAMESCRIPTINTERFACE), engine/CGameScriptInterface.h (FABLE_RETAIL_NSCRIPT: ActivateQuest slot 276).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GET_CHARSTRING
#define FABLE_RETAIL_NGLOBALCONSOLE_CONSOLEACTIVATEQUEST
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CGenericVar.h"
#include "engine/NGlobalConsole.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameScriptInterface.h"

void FABLE_FASTCALL NGlobalConsole::ConsoleActivateQuest(const std::vector<CGenericVar>& args)
{
    if (!CMainGameComponent::Get()->IsEditorActive()) {
        CCharString quest_name;
        args[0].Get(quest_name);
        CMainGameComponent::Get()->GetWorld().GetGameScriptInterface().ActivateQuest(quest_name);
    }
}