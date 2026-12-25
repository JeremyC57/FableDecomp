// Leaf: ??0CDrawAbilityButtonsPC@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONSPC
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/NPlayerGui_CDrawAbilityButtons.h"
// NPlayerGui::CDrawAbilityButtonsPC::CDrawAbilityButtonsPC(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawAbilityButtons(gui, list), own vtable, the button count at +0x28 set to 2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006579B0, length 37 bytes.
// Callees: NPlayerGui::CDrawAbilityButtons::CDrawAbilityButtons(CPlayerGui&, std::vector<CDrawBase*>&) @ 0x00651A7E. Vtable 0x0125A7D8 =
// NPlayerGui::CDrawAbilityButtonsPC (rtti-vtables.tsv). Shape: a speed body (the arguments are loaded into registers, not pushed through),
// the member store follows the vtable store. The member is Columns of the base class (both PDBs).

namespace NPlayerGui {

CDrawAbilityButtonsPC::CDrawAbilityButtonsPC(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawAbilityButtons(gui, illustrators)
{
    Columns = 2;
}

}
