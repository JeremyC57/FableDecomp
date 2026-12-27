// CTCInGameMenu::CTCInGameMenu(CThing&) -- the component of a thing: the menu is closed, five primitives, nothing to load or save
// Leaf: ??0CTCInGameMenu@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047DF8A, 245 bytes, `ret 4`, compiled for size. Class table: 0x01236804 (RTTI .?AVCTCInGameMenu@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, vector<CEnginePrimitiveHandle>::vector(n) 0x00485D30, map<CWideString, bool>::map 0x00486055, CTCBase::AddToGlobalTCs 0x00686ED0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCInGameMenu.h"

extern template std::vector<CEnginePrimitiveHandle>::vector(unsigned int);   // 0x00485D30, called out of line
// The destructors of the members have their homes compiled for speed; this file only names them, so it writes no copy of its own.
extern template std::vector<CEnginePrimitiveHandle>::~vector();              // 0x00440C40
extern template std::vector<CWideString>::~vector();                         // 0x00412130
extern template std::vector<CCharString>::~vector();                         // 0x00414EA0

CTCInGameMenu::CTCInGameMenu(CThing& thing)
    : CTCBase(thing), InGameMenuOpen(false), ActiveScreen(SCREEN_IN_GAME_MENU), ItemCount(0), ItemHighlightIndex(0), ItemTopIndex(0), PrimitiveHandles(5), LoadGameIndex(-1),
      CurStartPauseTime(0.0), AccumulativePausedTime(0.0), LastRenderTime(0.0), OpenInventory(false), m_pOKDialog(0), PVideoOptionsNotAcceptedDialog(0),
      PVideoOptionsChangedDialog(0), SaveGameToLoad(-1), VideoChangesTimer(-1.0), SaveGameIndex(-1), FramesToWaitToSave(-1), PSaveInProgress(0), PMousePointer(0), PYesNo(0)
{
    AddToGlobalTCs();
}
