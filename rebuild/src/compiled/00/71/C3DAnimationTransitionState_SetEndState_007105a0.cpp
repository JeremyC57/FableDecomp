// C3DAnimationTransitionState::SetEndState(const CIVCountedPointer<C3DAnimationStateBase>&) -- replaces EndState (+0xc): release the old state, adopt and addref the new one
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007105A0, length 55 bytes.
// Callees: CIVCountedPointeeBase vtable slot 1 (Delete, `call [eax+4]`) when the count reaches zero.
// Layout from engine/C3DAnimationTransitionState.h: StartState_Object +0x8, EndState_Object +0xc,
// Progress +0x10 (the header is flat, so the counted pointer is modelled locally over the same
// offsets). The argument is a reference to the counted pointer (`mov eax,[edi]`), re-read after
// the virtual call. Same inlined CIVCountedPointer::operator= as 0x00710600.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/007105a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetEndState@C3DAnimationTransitionState@@QAEXABV?$CIVCountedPointer@VC3DAnimationStateBase@@@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE_SETTERS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_EARLY_RETURN
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#include "rebuild_abi.h"
#include "engine/C3DAnimationTransitionState.h"

#include "stlport/fable_containers.h"
typedef CIVCountedPointer<C3DAnimationTransitionState> Handle;
namespace {typedef void (C3DAnimationTransitionState::*Setter)(const CIVCountedPointer<C3DAnimationStateBase>&);static Setter const& endStateSetter=&C3DAnimationTransitionState::SetEndState;}
