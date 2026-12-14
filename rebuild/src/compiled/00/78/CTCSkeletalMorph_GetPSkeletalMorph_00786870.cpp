// CTCSkeletalMorph::GetPSkeletalMorph() -- returns the current skeletal morph (counted pointer at +0x1c) by value, first recalculating it when the morph is marked dirty (+0xc)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00786870, length 44 bytes (+4 int3 padding).
// Callee: CTCSkeletalMorph::CalculateSkeletalMorph @ 0x00786700.
// Shape: the result comes back through the hidden pointer (`ret 4`, the result pointer read after the dirty block); the
// counted pointer is {object, count*} with an inline copy constructor that copies both words and bumps the shared count
// when there is one (`inc dword ptr [ecx]`); `pop esi` is scheduled into the null test.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   0x00786700
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/00786870 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetPSkeletalMorph@CTCSkeletalMorph@@QBE?BV?$CCountedPointer@VC3DSkeletalMorph@@@@XZ
// Flags: /O2 /Oy /Os
#define FABLE_RETAIL_CTCSKELETALMORPH_GETTER_PASS32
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

#ifndef FABLE_TEST_SKELETAL_GETTER_DECLARATIONS
// Retail stores this getter in a speed-built body and its 005ba0f8 counted-pointer destructor in a size-built COMDAT.
#pragma optimize("t",on)
const CCountedPointer<C3DSkeletalMorph> CTCSkeletalMorph::GetPSkeletalMorph() const
{
    if (Changed) {
        CalculateSkeletalMorph();
        Changed = false;
    }
    return PSkeletalMorph;
}

#pragma optimize("s",on)
#endif
