// CTCObjectAugmentations::AddNewSlot() -- append one empty augmentation slot while below the def's slot maximum
// Leaf: ?AddNewSlot@CTCObjectAugmentations@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00766D70, 86 bytes (+int3 pad to 96), plain `ret`.
// Caller: 0x005BEA1A (slot-count top-up loop between GetNumberOfSlots 0x00765D80 and
//   GetMaximumNumberOfSlots 0x00765D90, both of which are inlined here).
// Callee: std::vector<CDefPointer<const CThingBaseDef> >::_M_insert_overflow(pos, x, const __false_type&,
//   fill_len, atend) @ 0x005B3275 (an Ego-TU frame-pointer COMDAT shared by seven counted-pointer vectors).
// Shape: `if (GetNumberOfSlots() < GetMaximumNumberOfSlots()) Augmentations.push_back(CDefPointer())` -- a
//   signed compare of the `sar`-ed size against PDef->MaximumNumberOfSlots (+0x2C), then STLport push_back
//   inline: the null temporary stored at [esp+4] before the capacity test, the in-place copy folded to
//   `mov [ecx],0`, the overflow called with the __false_type tag byte at [esp+3], fill_len 1, atend true.
// Layout: PDB CTCObjectAugmentations: PDef +0x0C (CDefPointer<const CObjectAugmentationsDef>, one word),
//   LoadedFromSaveGame +0x10, Augmentations +0x14 (STLport vector, 12 bytes in retail).
//   CObjectAugmentationsDef: NumberOfSlots +0x28, MaximumNumberOfSlots +0x2C.
// B_SH_TATTOO (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; 0x005B3275 is called by its own name.
#define FABLE_RETAIL_CTCOBJECTAUGMENTATIONS_MEMBERS
#define FABLE_RETAIL_CTCOBJECTAUGMENTATIONS_SLOTS
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_TYPENAME
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_CTCHEROMORPH_TATTOO_CHANGE_MEMBERS
#define FABLE_RETAIL_CTCHEROMORPH_ADDTATTOO
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CTATTOODEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTattooDef.h"
#include "engine/CGameDefinitionManager.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CTCHeroMorph_SerialiseOwners.h"
#include "engine/CObjectAugmentationsDef.h"
#include "engine/CTCObjectAugmentations.h"

void CTCObjectAugmentations::AddNewSlot()
{
    if ((long)Augmentations.size() < PDef->MaximumNumberOfSlots)   // GetNumberOfSlots() < GetMaximumNumberOfSlots(), expanded in retail
        Augmentations.push_back(CDefPointer<const CThingBaseDef>());
}
