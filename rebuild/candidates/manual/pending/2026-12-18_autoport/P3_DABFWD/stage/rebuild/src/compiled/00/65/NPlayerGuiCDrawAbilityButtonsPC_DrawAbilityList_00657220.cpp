// NPlayerGui::CDrawAbilityButtonsPC::DrawAbilityList(const CEnginePrimitivePrepareInfo&, float) -- the PC override: forwards to
//   NPlayerGui::CDrawAbilityButtons::DrawAbilityList (0x0064DB2B), compiled as a tail call
// Leaf: ?DrawAbilityList@CDrawAbilityButtonsPC@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00657220, 5 bytes (`jmp rel32` to 0x0064DB2B). Virtual slot 4 of the NPlayerGui::CDrawAbilityButtonsPC vtable
//   0x0125A7D8; the base body 0x0064DB2B is slot 4 of the NPlayerGui::CDrawAbilityButtons vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?DrawAbilityList@CDrawAbilityButtonsPC@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@M@Z (protected);
//   the callee binds the base member's PDB spelling. Was a free extern "C" forwarder to the placeholder ForwardTarget_0064db2b.
// No shared header models CDrawAbilityButtonsPC (rebuild/include/engine has none), so the derived class is declared here over the shared base
//   engine/NPlayerGui_CDrawAbilityButtons.h with only the member this row defines; the override adds no slot.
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
#include "engine/CEnginePrimitiveHandle.h"
enum EEngine2DLayer;
#include "engine/NPlayerGui_CDrawAbilityButtons.h"

namespace NPlayerGui {
class CDrawAbilityButtonsPC : public CDrawAbilityButtons {
protected:
    virtual void DrawAbilityList(const CEnginePrimitivePrepareInfo& info, float alpha);   // slot 4, 0x00657220
};
}

void NPlayerGui::CDrawAbilityButtonsPC::DrawAbilityList(const CEnginePrimitivePrepareInfo& info, float alpha)
{
    NPlayerGui::CDrawAbilityButtons::DrawAbilityList(info, alpha);
}
