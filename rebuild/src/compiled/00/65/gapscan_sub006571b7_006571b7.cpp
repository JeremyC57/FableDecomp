// Empty member hook. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006571b7 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DrawExpressionButton@CDrawAbilityButtons@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@AAV?$vector@V?$CDefPointer@$$CBVCExpressionDef@@@@V?$allocator@V?$CDefPointer@$$CBVCExpressionDef@@@@@std@@@std@@JJJM@Z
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
#pragma optimize("s", on)
#include "engine/CEnginePrimitiveHandle.h"
enum EEngine2DLayer;
#include "engine/NPlayerGui_CDrawAbilityButtons.h"

namespace NPlayerGui {
void CDrawAbilityButtons::DrawExpressionButton(const CEnginePrimitivePrepareInfo&,
    std::vector<CDefPointer<const CExpressionDef> >&, long, long, long, float)
{
}
}
