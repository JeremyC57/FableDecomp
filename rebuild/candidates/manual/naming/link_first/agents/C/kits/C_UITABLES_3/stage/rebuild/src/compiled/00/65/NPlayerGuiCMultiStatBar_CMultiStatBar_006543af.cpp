// NPlayerGui::CMultiStatBar::CMultiStatBar(const CPlayerGuiDef&) -- CStatBar(def), own vtable, an empty update list, current update type 6, black opaque
//   colour, no graphic or effect, both timers 0.
// Leaf: ??0CMultiStatBar@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006543AF, length 80 bytes; frame-pointer size TU (`push ebp ; mov ebp,esp`, pass-through `push dword ptr
//   [ebp+8]`, `fldz ; fstp` float zeroes): `optimize("y",off)` + `("s",on)`.
// Callees: NPlayerGui::CStatBar::CStatBar(const CPlayerGuiDef&) @ 0x0065431D, the update list's constructor @ 0x00655BA9 (out of line: zeroes the
//   sentinel pointer, mallocs the 0x14-byte node and self-links it; manifest "std_list_allocate_sentinel_0x14_2"). Vtable 0x0125A758 =
//   NPlayerGui::CMultiStatBar (rtti-vtables.tsv): the chunk label "CTCCreatureFlyOnSpline::CTCCreatureFlyOnSpline" is propagated. Layout = Ego_r.pdb
//   CMultiStatBar less 0x10 bytes (the shipped CStatBar is 0x10 smaller, as the landed CCrimeStatBar 0x00654392 found, and the list is the 4-byte sentinel
//   pointer): Updates +0x68, CurrentType +0x6c, CurrentColour +0x70, CurrentGraphic +0x74, CurrentEffect +0x78, CurrentTimeLeft +0x7c, WaitingTimeLeft
//   +0x80.
// Shape: the list takes its allocator by const reference, so the empty allocator temporary is homed in the high byte of the consumed argument slot (`lea
//   eax,[ebp+0Bh]`); CRGBColour is stored R, G, B then A (its byte order is B, G, R, A and its constructor assigns in parameter order).
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CMultiStatBar.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
namespace NPlayerGui {
CMultiStatBar::CMultiStatBar(const CPlayerGuiDef& def)
    : CStatBar(def), CurrentType(STAT_UPDATE_COUNT), CurrentColour(0, 0, 0, 255), CurrentGraphic(0), CurrentEffect(0),
      CurrentTimeLeft(0.0f), WaitingTimeLeft(0.0f)
{
}
}
