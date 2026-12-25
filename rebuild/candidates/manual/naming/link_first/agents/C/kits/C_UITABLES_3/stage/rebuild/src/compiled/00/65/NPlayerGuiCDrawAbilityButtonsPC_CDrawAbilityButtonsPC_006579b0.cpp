// NPlayerGui::CDrawAbilityButtonsPC::CDrawAbilityButtonsPC(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawAbilityButtons(gui, list), own vtable, the
//   button count at +0x28 set to 2.
// Leaf: ??0CDrawAbilityButtonsPC@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006579B0, length 39 bytes.
// Callees: NPlayerGui::CDrawAbilityButtons::CDrawAbilityButtons(CPlayerGui&, vector<CDrawBase*>&) @ 0x00651A7E. Vtable 0x0125A7D8 =
//   NPlayerGui::CDrawAbilityButtonsPC (rtti-vtables.tsv). Shape: a speed body (the arguments are loaded into registers, not pushed through), the member
//   store follows the vtable store.
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONSPC
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
enum EEngine2DLayer;
#include "engine/NPlayerGui_CDrawAbilityButtons.h"
namespace NPlayerGui {
CDrawAbilityButtonsPC::CDrawAbilityButtonsPC(CPlayerGui& gui, std::vector<CDrawBase*>& drawList)
    : CDrawAbilityButtons(gui, drawList)
{
    Columns = 2;
}
}
