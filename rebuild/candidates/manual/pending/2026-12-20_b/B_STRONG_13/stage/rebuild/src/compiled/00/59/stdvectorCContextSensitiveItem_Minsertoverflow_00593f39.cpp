// std::vector<CTCInventory::CContextSensitiveItem >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@VCContextSensitiveItem@CTCInventory@@V?$allocator@VCContextSensitiveItem@CTCInventory@@@std@@@std@@IAEXPAVCContextSensitiveItem@CTCInventory@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593F39, 191 bytes, `ret 14h`.
// Element: CTCInventory::CContextSensitiveItem (12 bytes, PDB {ThingDefIndex, ButtonIndex, Priority}); the only
// caller is push_back @ 0x00594782 (this chunk), called by the landed CTCInventory::AddContextSensitivePreferredItem
// 0x0058502D on the static list @ 0x013B8B40.
// Callees: allocator::allocate(n, hint) @ 0x00592260 (out of line here: thiscall on the `_M_end_of_storage` proxy,
// malloc(n * 12) or null), __uninitialized_copy(first, last, result, const __false_type&) @ 0x005924D0 and
// __uninitialized_fill_n(first, n, x, const __false_type&) @ 0x005924F4 (this chunk; both `/Gr` `__fastcall`),
// free @ 0x00BFEA14 (the inline `_M_clear` deallocate).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_CONTEXTSENSITIVEITEM
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#pragma optimize("s", on)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CRGBColour.h"
#include "engine/CDefPointer.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CTCInventory.h"
template void std::vector<CTCInventory::CContextSensitiveItem >::_M_insert_overflow(CTCInventory::CContextSensitiveItem*, const CTCInventory::CContextSensitiveItem&, const std::__false_type&, unsigned int, bool);
