// CTCObjectAugmentations::HasAugmentationOfType(EObjectAugmentationType type) const -- whether any attached augmentation def has exactly this Type
// Leaf: ?HasAugmentationOfType@CTCObjectAugmentations@@QBE_NW4EObjectAugmentationType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007660C0, length 116 bytes (`ret 4`).
// Callees: CDefClassBase::GetSubDef<CAugmentationDef> @ 0x0042B248 (catalog <CAbilityDef> is a byte twin), the def's slot-1 release.
// Layout: PDB CTCObjectAugmentations: Augmentations +0x14 (vector<CDefPointer<CThingBaseDef const>>, one word each); CAugmentationDef
// Type +0x2C.
// Shape: `for (unsigned i = 0; i < size(); ++i)`, skip null defs, a zeroed CDefPointer<CAugmentationDef> per pass filled by GetSubDef
// and released by its inline dtor without a null test.
// Name (LF4 link-first, 2026-12-19): Ego_r.pdb 0x00775230 + FableWin.pdb 0x025ECCF0 ?HasAugmentationOfType@CTCObjectAugmentations@@QBE_NW4EObjectAugmentationType@@@Z, the spelling the retail callers bind at 0x007660C0
//   (was the made-up `long` parameter view of the same member). Ego_r order HasCombinationOfAugmentations < HasAugmentationOfType = retail order.
// Form: the body is the shared engine/CTCObjectAugmentations.h inline definition (FABLE_RETAIL_AUGMENTATION_PARTICLES branch, the prelude of
//   the landed caller 0x007677E0), emitted here as a pick-any COMDAT by the address-taking scaffolding helper (EXTRA_RULES "A caller copy
//   identical to a NODUPLICATES home", the r16 / 0x008C3510 form). The landed callers emit the same pick-any copy (comdat_cmp IDENTICAL).
#define FABLE_RETAIL_AUGMENTATION_PARTICLES
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#include "engine/CThing.h"
#include "engine/CTCObjectAugmentations.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef bool (CTCObjectAugmentations::*HasAugmentationOfTypePtr)(EObjectAugmentationType) const;
HasAugmentationOfTypePtr AddressOfHasAugmentationOfType() { return &CTCObjectAugmentations::HasAugmentationOfType; }
}
