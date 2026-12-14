//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::GetAbilityPositionMapping(std::vector<long>&) -- reset the mapping to the fixed button order 3, 1, 2
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0064D5E1, length 78 bytes.
//   Callees: vector<long>::erase(first, last) @ 0x00440590 (the inlined clear(): `push [esi+4] ; push [esi]`), vector<long>::push_back(const long&)
//   @ 0x00485FF3 three times. Frame-pointer size TU (`optimize("y",off)` + `("s",on)`); `this` is never read, so the body is a free
//   `__stdcall` function with one argument (`ret 4`). Shape: each push_back's temporary is homed in the dead argument slot
//   (`mov [ebp+8],imm ; lea eax,[ebp+8]`), the vector pointer stays in esi. The sibling @ 0x0064D593 writes a different order; the
//   manifest label "CDrawAbilityButtons::GetAbilityButtonMapping" names the family (two PC/pad mappings).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0064d5e1 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetAbilityPositionMapping@CDrawAbilityButtons@NPlayerGui@@MAEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CURSOR_ORIGINAL_DECLARATIONS_PASS22
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_IMPLICIT_DTOR
#pragma optimize("y", off)
#pragma optimize("s", on)
#include "engine/CEnginePrimitiveHandle.h"
enum EEngine2DLayer;
#include "engine/NPlayerGui_CDrawAbilityButtons.h"

namespace NPlayerGui {
void CDrawAbilityButtons::GetAbilityPositionMapping(std::vector<long>& mapping)
{
    mapping.clear();
    mapping.push_back(3);
    mapping.push_back(1);
    mapping.push_back(2);
}
}
