// CCategory::CCategory(CDefPointer def, CTCInventoryBase* inventory, long globalDefIndex) -- build an inventory category: no associated thing, an empty item vector sized to the def's NumberOfSlots, the def (shared), the owning inventory, its def index, no selection and the highlight on slot 0
// Leaf: ??0CCategory@NInventory@@QAE@V?$CDefPointer@$$CBVCInventoryCategoryDef@@@@PAVCTCInventoryBase@1@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BFCD9, length 133 bytes (ret 0Ch); a frame-pointer size TU
// (`leave`, `or dword ptr [esi+20h],-1`) = `#pragma optimize("s", on)`. Callers 0x005C01CB, 0x005C0287.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (PAssociatedThing's base; vtable
// CIntelligentPointer 0x01238C6C), the item vector's resize(n) @ 0x005C2AA9 (manifest label
// "CTCInventoryStats::OnSerialise" is propagated), CIntelligentPointer<CThing>::CIntelligentPointer(CThing*)
// @ 0x004A96F0, CIntelligentPointer::operator= @ 0x004A9760, CBaseIntelligentPointer::~CBaseIntelligentPointer
// @ 0x00A01C10, CInventoryCategoryDef virtual slot 1 (+0x04, destroy).
// Layout: retail CCategory (0x2C bytes; engine/CCategory.h is the PDB layout with a 16-byte vector, every member
// after it sits 4 bytes lower in retail -- see the landed CCategory sources): PAssociatedThing +0x00,
// ItemsInCategory +0x08, PDef +0x14, PInventory +0x18, GlobalDefIndex +0x1c, SelectedItemIndex +0x20,
// HighlightedItemIndex +0x24, Selected +0x28.
// Shape: the def arrives as a by-value CDefPointer (the def pointer in edi): the member copy bumps its count and the
// parameter's destructor releases it at the very end; NumberOfSlots (+0x40) is read straight through the stored
// member (no scoped reference); `PAssociatedThing = (CThing*)0` builds the 8-byte conversion temporary in
// the frame (an IMPLICIT conversion: its address is re-formed with `lea` after the constructor, an explicit
// temporary reuses the constructor's eax), assigns it out of line and runs its inline destructor's out-of-line base part.
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE     // 0x004A96F0
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE   // 0x004A9760
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE            // ~vector<NInventory::CItem> 0x005C1E30: declared only, no copy of it here
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL            // vector<NInventory::CItem>::resize(size_type) 0x005C2AA9
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ITEMQUERIES
#define FABLE_RETAIL_CCATEGORY_CTOR_DTOR_DECL
#define FABLE_RETAIL_CINVENTORYCATEGORYDEF_PARENTDEF
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/_quarantine/CInventoryCategoryDef.h"

NInventory::CCategory::CCategory(CDefPointer<const CInventoryCategoryDef> def, CTCInventoryBase* inventory, long globalDefIndex)
    : PDef(def), PInventory(inventory), GlobalDefIndex(globalDefIndex), SelectedItemIndex(-1), HighlightedItemIndex(0), Selected(false)
{
    ItemsInCategory.resize(PDef->NumberOfSlots);
    PAssociatedThing = (CThing*)0;
}

// Template instances are compiled with the optimize mode at the end of the source. Their homes in Fable.exe (0x004A9710) are /O2 /Oy bodies,
// so the command-line mode is restored here.
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
