// NPlayerGui::CDrawQuestInfo::CQuestInfoElementBar::CQuestInfoElementBar(const CThingPhysical& thing, const CRGBColour& colour, long graphic, float scale) -- a quest-info bar tracking a thing: empty value range, one colour for both bar colours, the thing pointer, UID and map number recorded
// Leaf: ??0CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@QAE@ABVCThingPhysical@@ABVCRGBColour@@JM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064A450, length 153 bytes, `ret 10h`.
// Callees: CQuestInfoElement::CQuestInfoElement(float scale) @ 0x00656795, CIntelligentPointer<const CThingPhysical>::CIntelligentPointer(const CThingPhysical*) @ 0x00655145.
// Vtable 0x0125A444. Layout: as the landed-in-chunk twin 0x00656B1B (PThing byte-aligned at +0x39, ThingUID 8-aligned
// at +0x48); the thing's UID at +0x18 and its map number (a short) at +0x8e.
// Shape: size TU (`optimize("s", on)` + `("y", off)`): each zero float is its own `fldz ; fstp`, the zero Graphic2 is
// `and dword [esi+34h],0`; both colours copy the same argument through the __forceinline CRGBColour copy ctor / Set.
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
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#include "stlport/fable_containers.h"
#include "engine/CThingPhysical.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElementBar::CQuestInfoElementBar(const CThingPhysical& thing, const CRGBColour& colour, long graphic, float scale)
    : CQuestInfoElement(scale), Value(0.0f), MaxValue(0.0f), MinValue(0.0f), Colour(colour), FadeColour(colour),
      Graphic1(graphic), Graphic2(0), ThingValid(true), PThing(&thing), ThingUID(thing.GetUniqueID()),
      ThingMapNumber(thing.GetCurrentMapNumber())
{
}
}
