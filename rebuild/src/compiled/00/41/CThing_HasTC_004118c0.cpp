// CThing::HasTC(ETCInterfaceType type) const -- whether the thing has the component of that interface type: UsingComponents.test(type)
//   (std::bitset<274>, range-checked: an out-of-range type prints "bitset" and aborts)
// Leaf: ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004118C0, 58 bytes: cmp type,112h ; jb ; push "bitset" ; call puts ; call abort ; then the word / bit test
//   of UsingComponents (+0x20) ; ret 4
// Identity: Ego_r.pdb + FableWin.pdb ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z (public, inline in the class: engine/CThing.h's default
//   `return UsingComponents.test(type);`). Retail's out-of-line copy is called by landed rows (0x00488620, 0x004C9D60, ...).
// Model: engine/CThing.h, default HasTC (no opt-in, no header edit).
// Fidelity: scaffolding, not retail. The helper below takes the member's address so this TU emits the in-class HasTC (a pick-any COMDAT,
//   GOTCHAS nf88 / nf387); the cast picks the non-template overload.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
namespace {
typedef bool (CThing::*HasTCFn)(ETCInterfaceType) const;
HasTCFn GetHasTC() { return static_cast<HasTCFn>(&CThing::HasTC); }
}