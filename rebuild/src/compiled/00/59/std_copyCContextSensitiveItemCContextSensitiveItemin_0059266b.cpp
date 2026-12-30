// std::__copy(CTCInventory::CContextSensitiveItem* first, last, result, random access) -- assigns the items one by one
// Leaf: ??$__copy@PAVCContextSensitiveItem@CTCInventory@@PAV12@H@std@@YIPAVCContextSensitiveItem@CTCInventory@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059266B, 45 bytes.
// Body: the shared template of stlport/fable_containers.h, instantiated on the proven types. Callers: the __copy_ptrs of the
// same type 0x00592D0A and vector<CContextSensitiveItem>::erase 0x0059310D.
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
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CRGBColour.h"
#include "engine/CDefPointer.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CTCInventory.h"
template CTCInventory::CContextSensitiveItem* __fastcall std::__copy(CTCInventory::CContextSensitiveItem*, CTCInventory::CContextSensitiveItem*, CTCInventory::CContextSensitiveItem*, const std::random_access_iterator_tag&, int*);
