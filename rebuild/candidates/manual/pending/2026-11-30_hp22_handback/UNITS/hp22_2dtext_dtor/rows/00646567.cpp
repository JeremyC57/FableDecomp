#pragma optimize("s",on)
// NPlayerGui::CDraw2DText::ClearPrimitivesIfNecessary() -- vftable slot 0 override: when not drawing, clear the text-primitive list, then the base CDrawBase::ClearPrimitivesIfNecessary
// Leaf: ?ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00646567, slot 0 of NPlayerGui::CDraw2DText's vftable 0x0125A5D0 (rtti-vtables-full.tsv). Callees:
//   list<CEnginePrimitive2DText>::clear() @ 0x00440770 on TextPrimitives (+0x28), then CDrawBase::ClearPrimitivesIfNecessary @ 0x00644627.
// Names: Ego_r.pdb and FableWin.pdb ?ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui@@UAEXXZ. Was the free-function stand-in
//   CDraw2DText_ClearPrimitivesIfNecessary over a row-local `struct CDraw2DText`, calling the stand-ins helper_440770 / base_644627.
// HP22 (2026-11-30): ported onto the new engine/NPlayerGui_CDraw2DText.h with the CDraw2DText unit (r449d: the header maps the row's local
//   CDraw2DText, which would flip its strict PASS to HEADER_POLICY). CDrawBase's retail branch (HANDLES, IMPLICIT_DTOR) with VSLOTS (slot 0
//   ClearPrimitivesIfNecessary, slot 1 ClearPrimitives); Drawing is CDrawBase's +0x18 flag; the list's clear() out of line, as 0x00443140.
//   The size pragma is kept from the landed row.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDraw2DText.h"

void NPlayerGui::CDraw2DText::ClearPrimitivesIfNecessary()
{
    if (!Drawing)
        TextPrimitives.clear();
    CDrawBase::ClearPrimitivesIfNecessary();
}
