// CTCInventoryClothing::~CTCInventoryClothing() -- kills the mannequin thing, clears the clothing menu entries, then destroys the members and both bases
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B7049, length 111 bytes. Size TU: `#pragma optimize("s", on)` (`pop ecx` after free).
// Callees: CThing::Kill(bool) @ 0x004C9B80, ClearClothingMenuEntries() @ 0x005B432C, the three STLport map destructors
// @ 0x004DD1C4 (ClothingItemMap), 0x004E6DF5 (MorphPrimitiveHandles), 0x004DD159 (CurrentClothingSelected) (manifest
// "CActiveFile::OnReadFinished", byte twins), free @ 0x00BFEA14, NInventory::CTCInventoryBase::~CTCInventoryBase @ 0x005C00A0 (tail jump).
// Shape: two vtable stores (0x0124356C primary, 0x01243558 for the NHeroInformationScreens::CBase subobject at +0x130),
// the members in reverse order, the POD vector's `if (start) free(start)` inline (`__forceinline`), then the inline empty
// CBase destructor re-stores its own vtable (0x0123A3E0) before the tail jump into the primary base.
// Layout: engine/CTCInventoryClothing.h is the PDB layout (16-byte containers, ClothingMenuEntries at +0x14C); the retail
// base CTCInventoryBase is 0x130 bytes and the containers are 12 bytes, so a local view carries the PDB names at:
// CBase vptr +0x130, ClothingMenuEntries +0x134, CurrentClothingSelected +0x140, MorphPrimitiveHandles +0x14C,
// PMannequin +0x158, UseMannequin +0x15C, LoadedFromSaveGame +0x15D, ClothingItemMap +0x160, ClothingList +0x16C.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005b7049 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CTCInventoryClothing@@UAE@XZ
// Flags: /O2 /Oy /W3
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

inline NHeroInformationScreens::CBase::~CBase() {}

CTCInventoryClothing::~CTCInventoryClothing()
{
    if (PMannequin)
        PMannequin->Kill(false);
    ClearClothingMenuEntries();
}
