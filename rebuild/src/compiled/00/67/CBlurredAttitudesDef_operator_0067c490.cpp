// CBlurredAttitudesDef::operator=(const CBlurredAttitudesDef& other) -- base assignment, then the id, the vector and flag block, the flag byte and the Attitudes vector
// Leaf: ??4CBlurredAttitudesDef@@QAEAAV0@ABV0@@Z
// Name fix (NF382): was CCardDef::operator=. Its only retail caller 0x0067D450 is the 0x48-stride vector operator= that the landed
//   COpinionReactionManagerDef::operator= 0x0067CE50 calls on its first member, and FableWin COpinionReactionManagerDef::operator=
//   calls vector<CBlurredAttitudesDef>::operator= there (opinion_reaction_manager_def.obj). The landed CBlurredAttitudesDef::Copy
//   0x0067C980 expands this same member-wise copy (base 0x00431F10, +0x25, the 0x00431F90 vector, the flag, 0x00471E44 on +0x3C).
//   CCardDef (vtable 0x01243A44) ends with two longs (Ego_r CardName / CardVal); its own operator= is 0x007D79C0.
//   The callee stand-ins keep their landed spellings. Same bytes.
// Pick-any form (NF387, T3 nf382 0x0067C490): the operator= is defined in the class, so it is an inline member and its COMDAT is
//   pick-any (Any), like the copies the other landed def TUs emit; HEAD's out-of-line definition was NoDuplicates and clashed with
//   them at link (NoDuplicates v Any counts as a duplicate). Same body, same bytes.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067C490, length 63 bytes (+ int3 padding).
// Callees: CBase_00431f10::operator= @ 0x00431F10 (the def base; manifest label CThingBuildingDef::operator=,
// propagated), retail vector<long>::operator= @ 0x00431F90 on the packed member at +0x29,
// CSubObject_00471e44::operator= @ 0x00471E44 on the member at +0x3c.
// Shared header (MC4_CARDDEF_1): now on engine/CBlurredAttitudesDef.h (FABLE_RETAIL_BLURRED_ATTITUDES_PASS29) with the CUIDef::operator= 0x00631720
//   def opt-ins; the implicit operator= expands the same chain (the +0x3C Attitudes vector's operator= 0x00471E44 out of line). Same bytes.
//   The local-model notes below describe the earlier body.
// Layout (packed; the offsets were first read from the constructor @ 0x007D7A00 of CCardDef, vtable 0x01243A44, which shares
// the def-chain prefix; the +0x3c member is the 12-byte STLport Attitudes vector, Ego_r CBlurredAttitudesDef):
// +0x25 long, +0x29 12-byte vector, +0x36 byte, +0x3c sub-object with its own operator=.
// Shape: memberwise assignment -- base operator= out of line, members in declaration order, `this`
// returned. Retail keeps `&other+0x29` in ebx and `this+0x29` in ebp and copies the flag byte at
// +0x0d FROM THOSE registers: the vector and the flag are one sub-object whose inline operator=
// is expanded here (a flat member list loads the byte from [edi+36h] instead).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CBlurredAttitudesDef.h"

namespace {
// Fidelity: scaffolding, not retail: the address of the implicit operator=, so this TU emits it as a pick-any COMDAT, as retail's own TUs do
// (the landed CBlurredAttitudesDef::Copy 0x0067C980 and three more TUs carry the same Any copy). Internal to this TU.
typedef CBlurredAttitudesDef& (CBlurredAttitudesDef::*TBlurredAttitudesAssign)(const CBlurredAttitudesDef&);
TBlurredAttitudesAssign ReferenceBlurredAttitudesAssign()
{
    return &CBlurredAttitudesDef::operator=;
}
}
