// CTCTavernGameSpotTheAddition::QuitMidGame() -- marks the game finished and not won, slides the cover fully over (1.0) and enters state 6
// Leaf: ?QuitMidGame@CTCTavernGameSpotTheAddition@@UAEXXZ
// Retail: Fable.exe @ 0x007D8140, 32 bytes (vtable 0x0126F814 slot 34 = QuitMidGame; the landed
//         ShoveHaPenny slot-34 body 0x007CF520 is the same shape without the cover).
// Callees: CTCTavernGameSpotTheAddition::PositionCover(float) 0x007D7F10, CTCTavernGame::SetState(long)
//          0x005E9B20.
// Members: GameFinished +0x28 and GameWon +0x21 (CTCTavernGame, PDB +0x30/+0x29: retail 8 lower).
// Shape: the constant argument push (`push 3F800000h`) is hoisted above the two byte stores.
// Layout (supersedes any local-model note above): engine/CTCTavernGame.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
// F1-H1 (P4A): the class is the shared engine/CTCTavernGameSpotTheAddition.h (public virtual QuitMidGame, the CTCTavernGame slot-34
// override; Ego_r.pdb + FableWin.pdb ?QuitMidGame@CTCTavernGameSpotTheAddition@@UAEXXZ) on CTCTavernGame's retail branch, with the
// opt-in set of the landed sibling 0x007D7C40; was a row-local model on CTCTavernGameDonor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTCTAVERNGAME_POSITIONMESH
#define FABLE_RETAIL_CTCTAVERNGAME_GETGAMESTATE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_CLEAR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_DOT_GROUPED
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_INPUTPROCESS_MOVEMENT
#define FABLE_RETAIL_CINPUTPROCESSTAVERNGAME_PRESSED_ACCESS
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTavernGameSpotTheAdditionDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCTavernGameSpotTheAddition.h"
#include "engine/CPlayerGui.h"
#include "engine/CWorld.h"
#include "fable_game.h"
#include "engine/CRGBColour.h"
#include "engine/EGameAction.h"
#include "engine/CInputEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/CInputProcessGameBase.h"
#include "engine/CInputProcessTavernGame.h"

void CTCTavernGameSpotTheAddition::QuitMidGame()
{
    GameFinished = true;
    GameWon = false;
    PositionCover(1.0f);
    SetState((ETavernGameStates)6);
}