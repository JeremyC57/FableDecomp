// Retail: Fable.exe (TLC, VC7.1) function @ 0x00656CAA, length 86 bytes.
// Leaf: ??0CQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAE@W4EMiniGameType@@@Z
// Callees: CQuestInfoElement::CQuestInfoElement(float scale) @ 0x00656795 (vtable 0x0125A2B4; ID, ScriptID and the handle vector zeroed, Scale =
//   argument; the manifest's "CVsyncCallbackTimerInfo" is propagated). Float 0x0122DCDC = 2.0f. Called by 0x0064FC40.
// Label correction: the manifest calls this "CTCWeapon::CTCWeapon"; the vtable it stores, 0x0125A46C, is
//   NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar's (rtti-vtables.tsv).
// Layout: Ego_r.pdb CQuestInfoElementMiniGameBar (72 bytes) with the retail 12-byte vectors (CQuestInfoElement is 0x1c bytes in retail): Type +0x1c,
//   Percentage +0x20, Colour +0x24, FadeColour +0x28 (CRGBColour, B G R A in memory), Updatable +0x2c, Graphic +0x30, ExtraElements +0x34 (vector<long>).
// Pragma: #pragma optimize("s", on) -- a size-optimised module (its neighbours use `push 6 ; pop eax`). Under "s" VC7.1 passes the float literal 2.0f as
//   `fld [pool] ; push ecx ; fstp [esp]` and stores 0.0f as `fldz ; fstp` (the speed build folds both into `push 40000000h` and the shared zero register;
//   /Op does not change that).
// Shape: the float base argument goes through `fld ; push ecx ; fstp [esp]`; the plain initialisers (Type, the 0.0f Percentage as `fldz ; fstp`) precede
//   the vtable store, the member objects with inline constructors follow it (each CRGBColour(r, g, b, a) stores R, G, B, A = +2, +1, +0, +3 from one `mov
//   al,0FFh`).
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENT_CTOR
#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/EGameAction.h"
class CCounter;
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElementMiniGameBar::CQuestInfoElementMiniGameBar(EMiniGameType type)
    : CQuestInfoElement(2.0f), Type(type), Percentage(0.0f), Colour(255, 255, 255, 255), FadeColour(255, 255, 255, 255),
      Updatable(true), Graphic(0)
{
}
}
