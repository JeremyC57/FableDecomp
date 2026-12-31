// NScript::COracleMinigameTestScript::CGamesmasterOracleMarker::Main() -- create the Oracle gamesmaster at the marker and yield until termination
// Leaf: ?Main@CGamesmasterOracleMarker@COracleMinigameTestScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail00F00AE0 length194; game slot91 CreateCreature008A9100, slot7 NewScriptFrame006E7410; ScriptThing slot6 GetPos004AA980.
// Naming wave 35: identity reg 00effebe "GamesmasterOracleMarker" in 00effe10; Alloc 00f00a10; vtable 012f7238 slot 1; PDB ?Main@CGamesmasterOracleMarker@COracleMinigameTestScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CGamesmasterOracleMarker::Main (wave3/labels_alloc.tsv); PDB ?Main@CGamesmasterOracleMarker@COracleMinigameTestScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CGamesmasterOracleMarker@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own)); same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/COracleMinigameTestScript.h"

void NScript::COracleMinigameTestScript::CGamesmasterOracleMarker::Main()
{
    CScriptThing gamesmaster = Game->CreateCreature("CREATURE_SS_ORACLE_GAMES_MASTER", Me.GetPos(), "OracleGamesmaster", false);
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}
