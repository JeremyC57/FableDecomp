// std::vector<CCameraTag>::_M_insert_overflow(pointer pos, const CSubtitledMessage::CCameraTag& x, const __false_type&, size_type fill_len, bool atend) -- STLport grow-and-insert of 24-byte camera tags: allocate old + max(old, fill_len), copy the head, construct the fill, copy the tail unless appending, free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCCameraTag@CSubtitledMessage@@V?$allocator@VCCameraTag@CSubtitledMessage@@@std@@@std@@IAEXPAVCCameraTag@CSubtitledMessage@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007196D0, length 238 bytes (+ int3 padding). __fastcall, `ret 14h`.
// Identity: the manifest label "Vector_ReallocateAndCopyMorphs" is wrong (no morphs). The push_back overflow of
//   vector<CSubtitledMessage::CCameraTag>: seven calls from CActionTalkBase::InitialiseDefaultCameraTags 0x007167E0
//   (the static DefaultCameraTags) and one from 0x00719ADA; `imul 2AAAAAABh ; sar edx,2` = divide by 24.
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

template void std::vector<CSubtitledMessage::CCameraTag, std::allocator<CSubtitledMessage::CCameraTag> >::_M_insert_overflow(CSubtitledMessage::CCameraTag *, CSubtitledMessage::CCameraTag const &, std::__false_type const &, unsigned int, bool);
