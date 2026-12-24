// CTCTavernGameSpotTheAddition::NewRound() -- run the base game's NewRound, then move the tavern game to state 0x27
// Leaf: ?NewRound@CTCTavernGameSpotTheAddition@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007D7B80, 32 bytes; slot 32 of the class's vtable 0x0126F814 (RTTI .?AVCTCTavernGameSpotTheAddition@@).
// Name: Ego_r.pdb and FableWin.pdb. Until 2026-12-23 the row stood on CTCTavernGame::EndCutFade, a name no PDB has.
// Callees: CTCTavernGame::NewRound 0x005E9A90 (qualified call), CTCTavernGame::SetState(ETavernGameStates) 0x005E9B20; the state's enumerator name is unproven.
#include <stddef.h>   // wchar_t = unsigned short under VC7.1 without /Zc:wchar_t
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/fable_script_text.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTCTavernGameSpotTheAddition.h"

void CTCTavernGameSpotTheAddition::NewRound()
{
    CTCTavernGame::NewRound();
    SetState((ETavernGameStates)0x27);
}
