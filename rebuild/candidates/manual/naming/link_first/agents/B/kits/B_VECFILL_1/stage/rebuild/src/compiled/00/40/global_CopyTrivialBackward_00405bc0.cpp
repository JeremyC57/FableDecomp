// std::__copy_trivial_backward(const char* first, const char* last, char* result) -- STLport `__copy_trivial_backward`: memmove [first, last) so that it ends at result, return the new start
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00405BC0, 26 bytes. Callee: memmove (MSVCR71 import
// thunk 0x00BFEAE6).
//
// Retail bytes:  mov eax,[result] ; sub edx,ecx ; test edx,edx ; jle R ; push edx ; push ecx ;
//   sub eax,edx ; push eax ; call memmove ; add esp,0xc ; R: ret 4
// The manifest label make_heap<CThing**,CThingCompare_BestForTargeting2> is propagated: the body
// is the byte-identical twin of the landed __copy_trivial_backward 0x00410D60 (only the memmove call
// displacement differs), the STLport trivial-type copy_backward helper. `__fastcall` (first in
// ecx, last in edx, result on the stack, `ret 4`); 14 call/jmp sites (0x00485276 .. 0x006560DF),
// i.e. a shared COMDAT that many pointer-vector inserts reach. Shape: `n > 0 ? memmove(result - n,
// first, n) : result` -- eax holds result from entry, the taken branch returns memmove's result.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00405bc0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /Gr
// Leaf: ?__copy_trivial_backward@std@@YIPAXPBX0PAX@Z
// B_VECFILL_1 (2026-12-22): the body is the shared stlport/fable_containers.h one, a pick-any COMDAT like the copies the vector rows emit (rule 3). It was a strong
//   definition written out here.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#include "stlport/fable_containers.h"
// Scaffolding, not retail: taking the address makes this file emit the inline function.
namespace {
typedef void* (__fastcall* CopyTrivialBackwardFunction)(const void*, const void*, void*);
CopyTrivialBackwardFunction AddressOfCopyTrivialBackward() { return &std::__copy_trivial_backward; }
}
