// CV_MazeResearchScript::CV_MazeResearchScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script ctor: script base, interface/data pair, vtable 0x012EE444, the empty Sword script thing and the empty cut-scene flag map
// Leaf: ??0CV_MazeResearchScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EA76E0, length 101 bytes (padded to 112), `ret 8`.
// Catalog label "CV_MurderTwistFinalScript" is wrong: the factory 0x00EA8690 (this ctor) is registered at 0x00CD8F62
// under "S_VMR" / "V_MazeResearch", and the PDB CV_MazeResearchScript layout fits the stores.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, CBaseClass::CBaseClass @ 0x0099A2D0 (the CScriptThing root; CScriptThing
// vtable 0x01238C8C), malloc @ 0x00BFEA0E (the map's 0x18-byte header).
// Layout (retail = Ego_r.pdb - 0x14): SwordTaken +0x48, BookRead +0x49, Sword +0x4c, cs_flags +0x58; size 0x64.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); the class is engine/CV_MazeResearchScript.h.
// Respell (agent BEH57, 2026-12-07, R56-3): the constructor's made-up self ??0CV_MazeResearchScript@NScript@@QAE@PAXPAVCGameScriptInterface@@@Z is the PDB
//   ??0CV_MazeResearchScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (FableWin): (CScriptDataBase* data,
//   CGameScriptInterfaceBase& game), the signature its Alloc calls.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CV_MAZERESEARCHSCRIPT_CTOR
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CV_MazeResearchScript.h"
inline CScriptThing::CScriptThing() { }   // expanded here (CBaseClass() 0x0099A2D0, vtable 0x01238C8C, an empty PImp)

NScript::CV_MazeResearchScript::CV_MazeResearchScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
