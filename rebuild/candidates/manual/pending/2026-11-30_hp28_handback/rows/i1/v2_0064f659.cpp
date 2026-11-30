#pragma optimize("y", off)
#pragma optimize("s", on)
// NPlayerGui::CDrawQuestInfo::CDrawQuestInfo(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, illustrators), own vtable, hidden mode with timers and counters cleared, the oracle-symbol list, handle vector, name/text strings and element list built, nine primitive handles reserved and the oracle handles cleared
// Leaf: ??0CDrawQuestInfo@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064F659, length 129 bytes; frame-pointer size TU (`push ebp ; mov ebp,esp`, the allocator
//   temporaries homed at [ebp+0Fh]): `optimize("y",off)` + `("s",on)` (HEAD's pragmas).
// Names (HP28, 2026-11-30): Ego_r.pdb + FableWin.pdb ??0CDrawQuestInfo@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@...; the landed CPlayerGui::CPlayerGui
//   0x0043B570 binds that spelling at this address (table). Was the local stand-in ??0CDrawQuestInfo@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z over a
//   row-local CDrawBase / CDrawQuestInfo model (local `virtual void v00()`).
// Vtable 0x0125A688 = ??_7CDrawQuestInfo@NPlayerGui@@6B@ (retail RTTI .?AVCDrawQuestInfo@NPlayerGui@@): slot 0 the class's own
//   ?ClearPrimitivesIfNecessary@CDrawQuestInfo@NPlayerGui@@UAEXXZ (0x00644D0E), slot 1 CDrawBase's ?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ
//   (0x00442760) (rtti-vtables-full.tsv; engine/NPlayerGui_CDrawBase.h VSLOTS order, engine/NPlayerGui_CDrawQuestInfo.h HP28_VIRTUALS).
// Callees: CDrawBase::CDrawBase(CPlayerGui&, vector<CDrawBase*>&) @ 0x0064CC65, _List_base<long>(const allocator&) @ 0x0042AB58
//   (OracleSymbols +0x40), CWideString::CWideString() @ 0x0099AED0 (Name +0x50, Text +0x54), _List_base<CCountedPointer<CQuestInfoElement> >
//   (const allocator&) @ 0x00655B33 (Elements +0x58), vector<CEnginePrimitiveHandle>::resize @ 0x00443F90 (+0x1c, 9),
//   vector<CEnginePrimitiveHandle>::erase(iterator, iterator) @ 0x00440D70 (OraclePrimitiveHandles.clear()).
// Layout: engine/NPlayerGui_CDrawQuestInfo.h (retail offsets: GuiMode +0x28, FadeInTimer +0x2c, MiniModeTimer +0x30, MiniMode +0x34,
//   FramesUntilMiniMode +0x38, MiniGameElementIndex +0x3c, OracleSymbols +0x40, OraclePrimitiveHandles +0x44, Name +0x50, Text +0x54,
//   Elements +0x58); GuiMode as Ego_r's EPlayerGuiMode (header HP28_GUIMODE; the default branch's `unsigned char[4]` value-initialised
//   emits no store under VC7.1, retail stores one dword 0 at +0x28).
// Form: NF517 K1 (0x0064DA8A) / HP26 0x0064E83F on the shared headers.
#define FABLE_RETAIL_STLP_LIST_BASE_VISIBLE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CDRAWQUESTINFO_HP28_VIRTUALS
#define FABLE_RETAIL_CDRAWQUESTINFO_HP28_GUIMODE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#include "fable_string.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
namespace NPlayerGui {
CDrawQuestInfo::CDrawQuestInfo(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(gui, illustrators), GuiMode((EPlayerGuiMode)0), FadeInTimer(0.0f), MiniModeTimer(0.0f), MiniMode(false), FramesUntilMiniMode(0),
      MiniGameElementIndex(0)
{
    PrimitiveHandles.resize(9);
    OraclePrimitiveHandles.clear();
}
}
