// NPlayerGui::CDrawQuestInfo::CQuestInfoElementBar::CQuestInfoElementBar(float maxValue, float minValue, const CRGBColour& colour, const CRGBColour& fadeColour, long graphic1, long graphic2, float scale) -- a quest-info bar with no thing attached: value starts full, colours/graphics from the arguments, thing pointer/UID/map cleared
// Leaf: ??0CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@QAE@MMABVCRGBColour@@0JJM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00656B1B, length 135 bytes, `ret 1Ch`.
// Callees: CQuestInfoElement::CQuestInfoElement(float scale) @ 0x00656795, CIntelligentPointer<const CThingPhysical>::CIntelligentPointer(const CThingPhysical*) @ 0x00655145 (with 0).
// Vtable 0x0125A444. Layout: PDB CQuestInfoElementBar less 4 (the retail STLport vector of the base is 12 bytes); PThing
// is byte-aligned at +0x39 (its own class is packed) while the 64-bit ThingUID keeps its 8-byte alignment (+0x48).
// Shape: size TU (`optimize("s", on)` + `("y", off)`: ebp frame, `fld ; push ecx ; fstp [esp]` for the float base
// argument); `Value(maxValue), MaxValue(maxValue)` gives `fst ; fstp`; each colour is the CRGBColour copy ctor calling
// an inline Set(r, g, b, a) (all four bytes loaded before any store); one zero register for the null thing.
// Name: Ego_r.pdb and FableWin.pdb (player_gui_draw_modules.obj); the class with its four virtual functions stands in engine/NPlayerGui_CDrawQuestInfo.h.
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENT_CTOR
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDBARHEALTH
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElementBar::CQuestInfoElementBar(float maxValue, float minValue, const CRGBColour& colour, const CRGBColour& fadeColour,
                                                           long graphic1, long graphic2, float scale)
    : CQuestInfoElement(scale), Value(maxValue), MaxValue(maxValue), MinValue(minValue), Colour(colour), FadeColour(fadeColour),
      Graphic1(graphic1), Graphic2(graphic2), ThingValid(false), PThing(0), ThingUID(0), ThingMapNumber(0)
{
}
}
