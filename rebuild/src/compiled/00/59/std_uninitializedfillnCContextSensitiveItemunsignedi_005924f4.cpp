// std::__uninitialized_fill_n for CTCInventory::CContextSensitiveItem -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAVCContextSensitiveItem@CTCInventory@@IV12@@std@@YIPAVCContextSensitiveItem@CTCInventory@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005924F4, 32 bytes, `ret 8` (`/Gr` `__fastcall`: first in ecx, n in edx, the
// value and the empty `__false_type` reference on the stack; returns the end of the filled range in eax).
// Only caller: vector<CTCInventory::CContextSensitiveItem>::_M_insert_overflow @ 0x00593F39 (the several-element
// arm; one element is the inline `_Copy_Construct`). The 12-byte record (PDB CTCInventory::CContextSensitiveItem
// {ThingDefIndex, ButtonIndex, Priority}) is the static ContextSensitivePreferredItems list @ 0x013B8B40.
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
template CTCInventory::CContextSensitiveItem* __fastcall std::__uninitialized_fill_n(CTCInventory::CContextSensitiveItem*, unsigned int, const CTCInventory::CContextSensitiveItem&, const std::__false_type&);
