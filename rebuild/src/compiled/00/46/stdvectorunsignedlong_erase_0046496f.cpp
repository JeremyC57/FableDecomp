// std::vector<unsigned long>::erase(unsigned long* first, unsigned long* last) -- STLport range erase of a POD vector: memmove the tail [last, finish) down onto first, finish = first + tail, return first
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046496F, length 52 bytes, `ret 8`.
// Callees: memmove @ 0x00BFEAE6.
// Label: the catalog "std_vector_push_copy_element" is wrong: the landed CQBanditCampScript::CheckAnyBanditsKilled
// (0x00D032F0) calls this body as vector<unsigned long>::erase(first, last) (its clear()); seven more callers.
// Model: STLport 4.x `erase(first, last)`: `__copy_ptrs(last, finish, first, _TrivialAss())` = __copy_trivial in its
// `(last == first) ? result : memmove(...) + n` form (inlined), the trivial _Destroy, `_M_finish = i`, `return first`.
// Shape: frame pointer with `push dword ptr [ebp+N]` pass-through arguments = size TU with /Oy off:
// #pragma optimize("y", off) + ("s", on).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0046496f (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?erase@?$vector@KV?$allocator@K@std@@@std@@QAEPAKPAK0@Z
// Flags: /O2 /Oy /W3
// The size-optimized range erase uses a frame pointer and expands STLport's pointer-copy helper.
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#include "stlport/fable_containers.h"

template unsigned long* std::vector<unsigned long>::erase(unsigned long*, unsigned long*);
