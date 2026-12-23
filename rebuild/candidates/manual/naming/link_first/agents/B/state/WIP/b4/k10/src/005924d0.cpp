// std::__uninitialized_copy for CTCInventory::CContextSensitiveItem -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAVCContextSensitiveItem@CTCInventory@@PAV12@@std@@YIPAVCContextSensitiveItem@CTCInventory@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005924D0, length 36 bytes, `ret 8`.
// Element: a 12-byte POD of three dwords; its implicit copy is a block copy, which the size-optimised TU emits
// as `mov esi,ecx ; mov edi,eax ; movsd ; movsd ; movsd` (the /O2 build copies through ebx instead). The record's
// class is not established (callers 0x00593F39): descriptive name.
// Size TU: no loop-head alignment and the movsd block copy -- `#pragma optimize("s", on)`.
// Byte twin: 0x005790C3 (separate COMDAT copy; distinct element namespace keeps one symbol per address).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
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
template CTCInventory::CContextSensitiveItem* __fastcall std::__uninitialized_copy(CTCInventory::CContextSensitiveItem*, CTCInventory::CContextSensitiveItem*, CTCInventory::CContextSensitiveItem*, const std::__false_type&);
