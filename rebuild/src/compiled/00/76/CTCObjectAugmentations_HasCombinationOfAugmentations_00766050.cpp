// CTCObjectAugmentations::HasCombinationOfAugmentations(EObjectAugmentationType typeMask) const -- whether the OR of the Type bits of every attached augmentation def covers all the requested bits
// Leaf: ?HasCombinationOfAugmentations@CTCObjectAugmentations@@QBE_NW4EObjectAugmentationType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00766050, length 110 bytes (`ret 4`).
// Callees: CDefClassBase::GetSubDef<CAugmentationDef> @ 0x0042B248 (catalog <CAbilityDef> is a byte twin), the def's slot-1 release.
// Layout: PDB CTCObjectAugmentations: Augmentations +0x14 (vector<CDefPointer<CThingBaseDef const>>, one word each); CAugmentationDef
// Type +0x2C.
// Shape: `for (unsigned i = 0; i < size(); ++i)`, skip null defs, a zeroed CDefPointer<CAugmentationDef> per pass filled by GetSubDef
// and released by its inline dtor without a null test.
// Model: the shared engine headers with their opt-ins; the shared GetSubDef<CAugmentationDef> body is visible, as retail's template is.
#define FABLE_RETAIL_AUGMENTATION_PARTICLES
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAUGMENTATIONDEF_SIZE_BODY
#define FABLE_RETAIL_CAUGMENTATIONDEF_STATGETTYPENAME   // the inline class-name body the home expands
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // ~CDefPointer<CDefClassBase> / Release copies = size-mode owners 0x0048550C / 0x00485033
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
#include "engine/CMainGameComponent.h"

// The body is the inline member of engine/CTCObjectAugmentations.h; the retail copy is its pick-any COMDAT, kept here by an address-of.
namespace {
typedef bool (CTCObjectAugmentations::*HasCombinationOfAugmentationsPtr)(EObjectAugmentationType) const;
HasCombinationOfAugmentationsPtr AddressOfHasCombinationOfAugmentations() { return &CTCObjectAugmentations::HasCombinationOfAugmentations; }
}
