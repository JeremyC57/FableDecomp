// std::vector::_M_insert_overflow(CHoverState* position, const CHoverState& x, const __false_type&, unsigned int fill_len, bool atend) -- (vector<CHoverState>, CHoverState being NCreatureMode::CModeHoverBase::CHoverState) STLport regrowth: allocate size + max(size, fill_len) records, copy the prefix, construct the fill, copy the suffix unless appending, destroy and free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCHoverState@CModeHoverBase@NCreatureMode@@V?$allocator@VCHoverState@CModeHoverBase@NCreatureMode@@@std@@@std@@IAEXPAVCHoverState@CModeHoverBase@NCreatureMode@@ABV345@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EC070, 304 bytes incl. int3 padding (290 of code), thiscall, `ret 14h`.
// Identity: the catalog's "std_vector_assign<CExplosionRing>" is propagated and wrong (retail CExplosionRing is 16 bytes
//   with no string). The single caller is the landed push_back 0x008EC1A0 and both __uninitialized_copy call sites of the
//   landed 0x008EBA90 sit in this body: the 0x18-byte element {CCharString, 12-byte CRadialArea, enum, float} is Ego_r.pdb
//   NCreatureMode::CModeHoverBase::CHoverState (as identified for the landed __uninitialized_fill_n 0x008EBAE0).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (STLport malloc allocator), __uninitialized_copy(first, last, result,
//   const __false_type&) 0x008EBA90 (landed), __uninitialized_fill_n(first, n, x, const __false_type&) 0x008EBAE0
//   (landed) -- both /Gr `__fastcall` -- CCharString::CCharString(const CCharString&) 0x0099EC30 and
//   CCharString::~CCharString() 0x0099EAE0.
// Shape: STLport 4.6 `_M_insert_overflow` verbatim (the same body as vector<C3DSkeletalBoneMorph> 0x0088B4F0): the
//   `(max)(__old_size, __fill_len)` reference select, the new block parked in fill_len's dead slot, every empty
//   __false_type temporary homed on atend's slot (same-TU noinline stand-ins, tags unnamed), the single-element case
//   placement-copies inline (the POD CRadialArea through `lea` pointers), _M_clear's _Destroy is the ~CCharString loop.
// Same-TU stand-ins for the out-of-line /Gr callees (real bodies, never inlined, tag parameters unnamed).
// Header port (DEF66, 2026-12-09, PRIORITY beh71 rest): the row-local class models are replaced by engine/NCreatureMode_CModeHoverBase.h and the STLport headers.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/NCreatureMode_CModeHoverBase.h"

template void std::vector<NCreatureMode::CModeHoverBase::CHoverState>::_M_insert_overflow(NCreatureMode::CModeHoverBase::CHoverState*, const NCreatureMode::CModeHoverBase::CHoverState&, const std::__false_type&, unsigned int, bool);
