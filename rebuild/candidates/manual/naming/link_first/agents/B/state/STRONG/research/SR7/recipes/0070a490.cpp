// Leaf: ?AddDecal@CTCTextureDecal@@QAEJJAAVCCompositeBlendDesc@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_NOINLINE
#define FABLE_RETAIL_CTCTEXTUREDECAL
#include "engine/CThing.h"
#include "engine/CTCTextureDecal.h"

long CTCTextureDecal::AddDecal(long original_texture_index, CCompositeBlendDesc& blend)
{
    long id = CurrentAllocEntryID++;
    Decals.push_back(CEntry(id, original_texture_index, blend));
    Dirty = true;
    ParentThing->SetAsRenderedThisFrame(4);
    return id;
}
