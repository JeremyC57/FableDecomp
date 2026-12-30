// CTCHeroAttachableAppearanceModifiers::~CTCHeroAttachableAppearanceModifiers() -- takes the component out of the owner's graphic appearance unless the owner is dead; the members go in reverse order
// Leaf: ??1CTCHeroAttachableAppearanceModifiers@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00706E00, 182 bytes. Called by the deleting destructor 0x00709970 (slot 0 of the class table 0x01264F0C).
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb.
// Callees: NGraphicAppearance::CTCGraphicAppearance::UnregisterComponent 0x004C0000, std::__destroy_aux<CModifierGraphic*> 0x00709350,
//   vector<vector<CModifierEntry> >::~vector 0x00709580, the set's _M_erase 0x004ABA70, free 0x00BFEA14, CTCBase::~CTCBase 0x00686830.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_HIDDENMATERIALS_TYPED
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_VT_CTCHEROATTACHABLEAPPEARANCEMODIFIERS
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTextureReplacementDef.h"
namespace NGraphicAppearance { class CPrimitive; }
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
extern template std::vector<std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> >::~vector();   // 0x00709580, called out of line

CTCHeroAttachableAppearanceModifiers::~CTCHeroAttachableAppearanceModifiers()
{
    if (!ParentThing->IsDead())
        ParentThing->GetTCGraphicAppearance()->UnregisterComponent(*this);
}
