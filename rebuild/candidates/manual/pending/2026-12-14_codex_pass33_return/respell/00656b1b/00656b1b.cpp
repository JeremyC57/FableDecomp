// Leaf: ??0CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@QAE@MMABVCRGBColour@@0JJM@Z
// Flags: /O2 /Oy /W3
#pragma optimize("y", off)
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#pragma optimize("s", on)
#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "engine/EGameAction.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"

NPlayerGui::CDrawQuestInfo::CQuestInfoElementBar::CQuestInfoElementBar(
        float maximum, float minimum, const CRGBColour& colour, const CRGBColour& fadeColour,
        long graphic1, long graphic2, float scale)
    : CQuestInfoElement(scale), Value(maximum), MaxValue(maximum), MinValue(minimum),
      Colour(colour), FadeColour(fadeColour), Graphic1(graphic1), Graphic2(graphic2),
      ThingValid(false), PThing(0), ThingUID(0), ThingMapNumber(0)
{
}
