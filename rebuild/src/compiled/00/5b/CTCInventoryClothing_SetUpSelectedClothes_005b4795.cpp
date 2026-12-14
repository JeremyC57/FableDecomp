// CTCInventoryClothing::SetUpSelectedClothes() -- rebuilds the worn-clothing map: every selected item that is not a whole suit and whose appearance modifier names a suit part is recorded as that part's item
// Retail 0x005B4795, 269 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: map<EClothingSuitPart, long>::clear 0x004DB795 (manifest "CTCCarryable::OnKill" is propagated),
// NInventory::CTCInventoryBase::GetAllSelectedItems(vector<long>&) const 0x005BEAF5, CTCBase::GetDefinitionManager const 0x006869D0,
// CDefinitionManager::GetDef<CThingBaseDef>(long, CDefPointer<const CThingBaseDef>*) const 0x0042AF3C, CDefClassBase::GetSubDef<CHeroSuitDef> 0x005935C4 and
// GetSubDef<CAppearanceModifierDef> 0x0057FF92, map<EClothingSuitPart, long>::operator[](const key&) 0x005BBBF3, free
// 0x00BFEA14, the defs' slot 1 on release.
// Shape: the selected item vector is a zeroed local freed inline at the end; each positive item fetches its def, then
// (unless it is a suit) its appearance modifier into the def's now-dead out slot; a non-zero suit part maps to the item
// (the element address is formed before the map call); the modifier is released without a null test, the suit and the
// def with one (the shared zero register `esi`).
// Layout (retail): CurrentClothingSelected map +0x140 (as the landed ctor 0x005B7049); CAppearanceModifierDef suit part
// +0x4C.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
//   Same-TU stand-in for the FindDef_s7r_0 instantiation (template bodies are compiled in the caller's TU): reads the const-reference
//   arguments (not the empty tags), stores the out pointers, lets no argument escape.
//   Same-TU body of GetSubDef (retail instantiates it in this TU): fetch the def, then assign it to the out pointer the way
//   CDefPointer::operator= does (read the old pointer, release it when different, store the new one).
//   Same-TU stand-in for the FindDef_s7r_1 instantiation (template bodies are compiled in the caller's TU): reads the const-reference
//   arguments (not the empty tags), stores the out pointers, lets no argument escape.
//   Same-TU body of GetSubDef (retail instantiates it in this TU): fetch the def, then assign it to the out pointer the way
//   CDefPointer::operator= does (read the old pointer, release it when different, store the new one).
//   Same-TU stand-in for the FindDef_s7r_2 instantiation (template bodies are compiled in the caller's TU): reads the const-reference
//   arguments (not the empty tags), stores the out pointers, lets no argument escape.
//   Same-TU body of GetDef (retail instantiates it in this TU): fetch the def, then assign it to the out pointer the way
//   CDefPointer::operator= does (read the old pointer, release it when different, store the new one).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005b4795 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetUpSelectedClothes@CTCInventoryClothing@@AAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_CHEROSUITDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CTCINVENTORYBASE_GETALLSELECTEDITEMS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES
#define FABLE_RETAIL_CTCINVENTORYBASE_PASS22_DTOR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#define FABLE_RETAIL_CLOTHING_LIFETIME_PASS33
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_MENUENTRIES
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_LISTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_ACTIVATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SELECT
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_HISCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_PROCESSBUTTONARELEASED
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s", on)
#include "engine/CTCInventoryClothing.h"

#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroSuitDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CDefClassBase_GetSubDef.h"

void CTCInventoryClothing::SetUpSelectedClothes()
{
    CurrentClothingSelected.clear();
    std::vector<long> items;
    GetAllSelectedItems(items);
    for (unsigned long i = 0; i < items.size(); ++i) {
        if (items[i] > 0) {
            CDefPointer<const CThingBaseDef> baseDef;
            GetDefinitionManager().GetDef(items[i], &baseDef);
            CDefPointer<const CHeroSuitDef> suit;
            if (!baseDef->GetSubDef(&suit)) {
                CDefPointer<const CAppearanceModifierDef> modifier;
                baseDef->GetSubDef(&modifier);
                if (modifier->SuitPart != 0)
                    CurrentClothingSelected[modifier->SuitPart] = items[i];
            }
        }
    }
}
