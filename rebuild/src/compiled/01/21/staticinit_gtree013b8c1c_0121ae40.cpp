// `dynamic initializer for 'CAnimationEntry::RegisteredComponentsByToken'' (0x013B8C1C) -- builds the empty STLport map (header node from malloc); registers the exit destructor 0x012290C0 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121AE40, 60 bytes.
// Name: Ego_r.pdb animation_set.obj and FableWin.pdb have `dynamic initializer for 'CAnimationEntry::RegisteredComponentsByToken''; second source: the landed 0x005DD670 fills it (kit E4_STATICS_1).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/CAnimationEntry.h"

std::map<CCharString, CIVCountedPointer<CAnimComponentBase> > CAnimationEntry::RegisteredComponentsByToken;   // 0x013B8C1C
