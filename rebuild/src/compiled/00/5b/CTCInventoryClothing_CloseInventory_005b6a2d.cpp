// CTCInventoryClothing::CloseInventory() -- clears the morph primitive handles, drops the mannequin flag, kills and forgets the mannequin thing, marks the inventory closed and clears the clothing menu entries
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B6A2D, length 57 bytes; size TU (`and dword ptr [edi],0` zero store, sibling `jmp`).
// Virtual slot 31 of the CTCInventoryClothing vtable 0x0124356C.
// Callees: the 12-byte retail std::map clear @ 0x004E4108 on +0x14C (manifest "CTCCarryable::OnKill" is propagated), CThing::Kill(bool)
// @ 0x004C9B80 with false, and the out-of-line ClothingMenuEntries clear @ 0x005B432C (`erase(first, last)` on the vector at +0x134;
// manifest "Unwind@00fbdab0" is wrong), tail-called.
// Model: engine/CTCInventoryClothing.h (PDB) has MorphPrimitiveHandles +0x16C, PMannequin +0x17C, UseMannequin +0x180; retail uses
// +0x14C / +0x158 / +0x15C, and the base's InventoryOpen is +0x58, so a local view carries the PDB names at the retail offsets.
// Shape: PMannequin is addressed through `lea edi,[esi+158h]` (tested, then zeroed through edi); the UseMannequin clear written
// before the `if` is scheduled between the null test and its branch.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005b6a2d (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?CloseInventory@CTCInventoryClothing@@UAEXXZ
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

void CTCInventoryClothing::CloseInventory()
{
    MorphPrimitiveHandles.clear();
    UseMannequin = false;
    if (PMannequin) {
        PMannequin->Kill(false);
        PMannequin = 0;
    }
    InventoryOpen = false;
    ClearClothingMenuEntries();
}
