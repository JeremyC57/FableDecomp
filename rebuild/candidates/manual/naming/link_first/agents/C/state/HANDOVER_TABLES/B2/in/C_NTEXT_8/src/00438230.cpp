// CPlayerGui::ClearGui() -- clear the health, stamina, ability-button, quick-access and melee-effect displays, stop every illustrator drawing and clear it, then clear the subtitles
// Leaf: ?ClearGui@CPlayerGui@@QAEXXZ
// Option S owner (NF518, F516-2): this TU also emits the CDrawBase::ClearPrimitivesIfNecessary vcall thunk ??_9@$BA@AE, retail 0x0043E420, whose thin row
//   00/43/NPlayerGuiCDrawBase_vcall0_0043e420.cpp includes this file.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438230, length 133 bytes.
// Callees: the five draw classes' clear methods (0x00644644, 0x0064464C, 0x0064528A, 0x00645605, 0x00645821: ecx-adjusting
// thunks, manifest labels are STL noise), for_each<CDrawBase**, mem_fun_t> @ 0x0043F310 (`__fastcall`, functor result in
// the frame word), the CDrawBase::ClearPrimitivesIfNecessary vcall thunk @ 0x0043E420, CSubtitleRenderer::Clear(bool) @ 0x00492BAB.
// Layout: engine/CPlayerGui.h (retail offsets under FABLE_RETAIL_CPLAYERGUI_MEMBERS), the block of its unit (PeekGuiDef 0x00438570).
// Shape: the Drawing reset is a loop over [begin, end) with end cached and the false byte hoisted into dl; the
// second pass is `for_each(begin, end, mem_fun(&CDrawBase::ClearPrimitivesIfNecessary))` with end read first.
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_SETASDRAWING
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_STLP_MEM_FUN_PTR
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_PLAYER_GUI_UNIT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_CLEAR
#include "engine/NPlayerGui_CCrimeStatBar.h"
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/NPlayerGui_CDrawAbilityButtons.h"
#include "stlport/fable_algorithm.h"

// engine/NPlayerGui_CDrawHealth.h has ClearEffects only with a body; Fable.exe calls it. The headers of the other three declare none.
namespace NPlayerGui {
class CDrawHealth { public: void ClearEffects(); };                // 0x00644644
class CDrawStamina { public: void ClearEffects(); };               // 0x0064464C
class CDrawQuickAccessIcons { public: void ClearEffects(); };      // 0x00645605
class CDrawMeleeActionButtonEffects { public: void ClearEffects(); };   // 0x00645821
}

void CPlayerGui::ClearGui()
{
    PDrawHealth->ClearEffects();
    PDrawStamina->ClearEffects();
    PDrawAbilityButtons->ClearEffects();
    PDrawQuickAccessIcons->ClearEffects();
    PDrawMeleeActionButtonEffects->ClearEffects();
    std::vector<NPlayerGui::CDrawBase*>::iterator last = Illustrators.end();
    for (std::vector<NPlayerGui::CDrawBase*>::iterator it = Illustrators.begin(); it != last; ++it)
        (*it)->SetAsDrawing(false);
    std::for_each(Illustrators.begin(), Illustrators.end(), std::mem_fun(&NPlayerGui::CDrawBase::ClearPrimitivesIfNecessary));
    SubtitleRenderer.Clear(true);
}
