// C3DAnimationBlendState::SetSkeletalMorph(const CCountedPointer<const C3DSkeletalMorph>&) -- unshares the data block, then replaces its SkeletalMorph (+0x18): release the old count block (destroy + free at zero), adopt the new object/block, addref
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3C350, length 79 bytes.
// Callees: C3DAnimationBlendState::MakeOwnCopyOfData @ 0x00A3C1A0; the block's destroy function
// (`call [block+4]` with the object in ecx); operator delete @ 0x00BFE9BC.
// C3DAnimationBlendState is {vptr, CIVCountedPointer<CSharedData> Data}; CSharedData has
// BaseAnimation +8, the 12-byte retail CArray CombinationBlends +0xc and the non-intrusive
// CCountedPointer {object, count block} SkeletalMorph at +0x18 (PDB +0x1c with the 16-byte Ego
// CArray). The count block is {references, destroy, object}. The inlined CCountedPointer::operator=
// reads the source's object and block into registers first (ebx/edi survive the destroy call),
// compares blocks, decrements through a reference (the block is re-read before the zero test),
// destroys and frees on zero, then stores object and block and bumps the new block's count.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/00a3c350 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetSkeletalMorph@C3DAnimationBlendState@@QAEXABV?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_ACCESSORS
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_C3DANIMATIONSTATE_ACCESSORS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SETSKELETALMORPH
#define FABLE_RETAIL_CANIMATETHING_CALCCACHEDANIMS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/CAnimateThing.h"
#include "engine/CThing.h"
#include "engine/CTCSkeletalMorph.h"

#ifndef FABLE_TEST_SKELETAL_SET_DECLARATIONS
void C3DAnimationBlendState::SetSkeletalMorph(const CCountedPointer<const C3DSkeletalMorph>& morph)
{
    MakeOwnCopyOfData();
    Data->SkeletalMorph = morph;
}

#endif
