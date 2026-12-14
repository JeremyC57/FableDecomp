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
