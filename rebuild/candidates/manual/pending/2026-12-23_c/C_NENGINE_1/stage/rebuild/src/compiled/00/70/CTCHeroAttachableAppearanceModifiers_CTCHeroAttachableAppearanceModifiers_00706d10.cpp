// CTCHeroAttachableAppearanceModifiers::CTCHeroAttachableAppearanceModifiers(CThing&) -- bases, cleared change flags, empty containers, three empty lists of appearance modifiers; registers the component with the owner's graphic appearance
// Leaf: ??0CTCHeroAttachableAppearanceModifiers@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00706D10, 226 bytes, `ret 4`. Class tables 0x01264F0C (CTCBase) and 0x01264EF4 (+0xC, CAGraphicAppearanceComponent).
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, malloc 0x00BFEA0E (the header node of the set, the block of three lists),
//   vector<CModifierEntry>::vector(const vector&) 0x00708830, NGraphicAppearance::CTCGraphicAppearance::RegisterComponent 0x004BD390.
// Shape: the members of the shared header in their order; AppearanceModifiers is STLport's `explicit vector(size_type)`: allocate, then fill with
//   copies of an empty list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_REGISTERCOMPONENT
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE   // 0x00708830, called, its body in sight
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_HIDDENMATERIALS_TYPED
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_VT_CTCHEROATTACHABLEAPPEARANCEMODIFIERS
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTextureReplacementDef.h"
namespace NGraphicAppearance { class CPrimitive; }
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

CTCHeroAttachableAppearanceModifiers::CTCHeroAttachableAppearanceModifiers(CThing& owner)
    : CTCBase(owner), FrameLastChanged(0), Changed(false), RecreatePrimitives(false), AppearanceModifiersLoaded(false),
      AppearanceModifiers(3)
{
    ParentThing->GetTCGraphicAppearance()->RegisterComponent(*this);
}
