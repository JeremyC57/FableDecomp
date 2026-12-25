// NPlayerGui::CDrawQuestInfo::CQuestInfoElementTick::CQuestInfoElementTick(long, bool, float) -- a tick-box quest-info element: base element(scale), the
//   graphic, an empty wide-string text and the ticked flag.
// Leaf: ??0CQuestInfoElementTick@CDrawQuestInfo@NPlayerGui@@QAE@J_NM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00656C3C, length 55 bytes.
// Callees: the CQuestInfoElement base constructor @ 0x00656795 (one float argument, pushed as a copy: `fld [esp+0Ch] ; push ecx ; fstp [esp]`; it stores
//   the base vtable 0x0125A2B4, zeroes ID/ScriptID and the handle vector and stores Scale), CWideString::CWideString(const wchar_t*) @ 0x0099B6B0 with the
//   empty literal @ 0x0122D70C. Vtable 0x0125A518 = NPlayerGui::CDrawQuestInfo::CQuestInfoElementTick (rtti-vtables.tsv).
// Layout (PDB Graphic +0x20, Text +0x24, Ticked +0x28; retail 4 lower after the base's 12-byte handle vector): Graphic +0x1c, Text +0x20, Ticked +0x24
//   (the landed UpdateTick @ 0x00644EC4 reads Ticked at +0x24).
// Shape: a size-optimised TU like the landed CQuestInfoElementCounterList constructor (0x00656C0A): the base call, the derived vtable and the Graphic
//   store, the text constructor, then the flag byte; `ret 0Ch`.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElementTick::CQuestInfoElementTick(long graphic, bool ticked, float scale)
    : CQuestInfoElement(scale), Graphic(graphic), Text(L""), Ticked(ticked)
{
}
}
