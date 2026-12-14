// _Uninit_fill_n<CScriptThing*> -- placement-copy `count` copies of value from first (12-byte elements, copy ctor @ 0x004ABE90), return the advanced pointer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D34D10, oracle length 42 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  test edx,edx ; push esi ; mov esi,ecx ; jbe E ; push edi ; mov edi,edx ; L: test esi,esi ; je S ; push [value] ; mov ecx,esi ; call CScriptThing::CScriptThing(const CScriptThing&) ; S: add esi,0xc ; dec edi ; jne L ; pop edi ; E: mov eax,esi ; pop esi ; ret 4
// Retail std::vector helper (Dinkumware `_Uninit_fill_n`, __fastcall: first in ecx, count in edx,
// the value reference on the stack): copy-constructs `count` elements in place with
// placement new (hence the null test on the destination) through the out-of-line copy
// constructor @ 0x004ABE90 and returns the advanced destination. `ret 4` pops the value
// reference. The element type is named from the copy constructor's label when
// unique. One of 12 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00d34d10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$uninitialized_fill_n@PAVCScriptThing@@IV1@@std@@YIPAVCScriptThing@@PAV1@IABV1@@Z
// Flags: /O2 /Oy /W3
// Descriptive: STLport uninitialized_fill_n, typed by the enclosing vector and its CScriptThing copy constructor.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include <new>

namespace std {
template<> CScriptThing* FABLE_FASTCALL uninitialized_fill_n(
    CScriptThing* position, unsigned int count, const CScriptThing& value)
{
    for (; 0 < count; --count, ++position) new (position) CScriptThing(value);
    return position;
}
}
