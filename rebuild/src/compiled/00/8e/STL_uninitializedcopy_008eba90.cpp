// std::__uninitialized_copy(CHoverState*, CHoverState*, CHoverState*, const __false_type&) -- copy-construct the range [first, last) into raw storage at result and return the end of the copies
// Leaf: ??$__uninitialized_copy@PAVCHoverState@CModeHoverBase@NCreatureMode@@PAV123@@std@@YIPAVCHoverState@CModeHoverBase@NCreatureMode@@PAV123@00ABU__false_type@0@@Z
// Retail 0x008EBA90, 0x50 bytes, __fastcall (first in ecx, last in edx, result and the empty tag by reference on the
//   stack, `ret 8`), returns the end of the copies in eax. Manifest label "_Copy_backward<CExplosionRing*,...>" is
//   propagated and wrong: retail CExplosionRing is 16 bytes with no string, while this element is 0x18 bytes starting
//   with a CCharString. Both call sites (0x008EC0DC, 0x008EC147) are in vector<CHoverState>::_M_insert_overflow
//   0x008EC070 (the landed push_back 0x008EC1A0 calls it), so the element is NCreatureMode::CModeHoverBase::CHoverState
//   (Ego_r.pdb, as identified for the landed sibling __uninitialized_fill_n 0x008EBAE0).
// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)` = `for (; first != last; ++first,
//   ++cur) _Construct(&*cur, *first)`: the placement new keeps VC's `test edi,edi` null test, CHoverState's implicit
//   copy is memberwise (CCharString declares a copy ctor): the string call, the 12-byte CRadialArea through `lea`
//   (eax/ecx) and the two words.
// Header port (DEF66, 2026-12-09, PRIORITY beh71 rest): the row-local class models are replaced by engine/NCreatureMode_CModeHoverBase.h and the STLport headers.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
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

template NCreatureMode::CModeHoverBase::CHoverState* __fastcall std::__uninitialized_copy<NCreatureMode::CModeHoverBase::CHoverState*, NCreatureMode::CModeHoverBase::CHoverState*>(NCreatureMode::CModeHoverBase::CHoverState*, NCreatureMode::CModeHoverBase::CHoverState*, NCreatureMode::CModeHoverBase::CHoverState*, const std::__false_type&);
