// Retail: Fable.exe (TLC, VC7.1) function @ 0x00654392, length 29 bytes.
// Leaf: ??0CCrimeStatBar@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z
// Callees: NPlayerGui::CStatBar::CStatBar @ 0x0065431D. Vtable 0x0125A748 = NPlayerGui::CCrimeStatBar (rtti-vtables.tsv).
// Shape: the size-optimised TU (odd address in the /Os region) forwards the argument with `push dword ptr [esp+8]` and stores the float zero through the
//   x87 (`fldz ; fstp`). PDB CCrimeStatBar (128 bytes) puts NormalisedTimeLeft at +0x7c; retail stores it at +0x6c (the base is 0x10 bytes smaller in the
//   shipped build).
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CCrimeStatBar.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CCrimeStatBar::CCrimeStatBar(const CPlayerGuiDef& def)
    : CStatBar(def), NormalisedTimeLeft(0.0f)
{
}
}
