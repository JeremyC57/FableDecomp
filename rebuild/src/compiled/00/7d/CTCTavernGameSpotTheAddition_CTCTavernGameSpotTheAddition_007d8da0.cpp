// CTCTavernGameSpotTheAddition::CTCTavernGameSpotTheAddition(CThing& owner) -- constructor: tavern-game ctor, own vtable, empty knick-knack vector, target time from the def's last prize score, pointer and its scale cleared
// Leaf: ??0CTCTavernGameSpotTheAddition@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007D8DA0, 113 bytes, `ret 4`; vtable 0x0126F814 (RTTI .?AVCTCTavernGameSpotTheAddition@@).
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: CTCTavernGame::CTCTavernGame(CThing&) 0x005EC8A0; CTCTavernGame::GetDef(CDefPointer*) 0x005EA000; the def's virtual slot 1 when its count reaches 0.
// Layout: engine/CTCTavernGameSpotTheAddition.h; the last element of CTavernGameDef::PrizeScores (+0x174, 0x30-byte CPrizeScoreDef) gives the target time.
// TU (2026-12-23): the row's local classes are gone. The object also emits the class table, the deleting destructor 0x007D9ED0 and the compiler-generated
//   destructor 0x007D9EF0; both rows are Option S thin rows of this file.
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
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTAVERNGAMEDEF_PRIZESCORES_VECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/fable_script_text.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTCTavernGameSpotTheAddition.h"

CTCTavernGameSpotTheAddition::CTCTavernGameSpotTheAddition(CThing& owner)
    : CTCTavernGame(owner)
{
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    TargetTime = (def->PrizeScores.end() - 1)->Score;
    PointerScale = 0.0f;
    Pointer = 0;
}
