// new(void* a0, void* a1) -- `__cdecl`: returns argument 1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00405C10, oracle length 5 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov eax, dword ptr [esp + 8] ; ret 
// Tiny-body shape `ReturnArg` synthesised from the instruction pattern; the manifest label is
// propagated where it is a plain name, the other names are descriptive.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00405c10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??2@YAPAXIPAX@Z
// Flags: /O2 /Oy /W3
// Placement new from VC7.1 <new>. The list construction path at 009F7AD0
// calls this overload. FableWin 01877480 and Ego_r 00404F80 agree.
#include <new>

// Fidelity: compilation witness for the inline placement overload.
namespace {
typedef void* (__cdecl *Placement)(size_t, void*);
template<class F> inline F PlacementNewAddress() { return &operator new; }
template Placement PlacementNewAddress<Placement>();
}
