// CCombatSequenceBase::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CCombatSequenceBase expanded (vtable store, destroy the CombatActions range, free the block), then operator delete for flag bit 0; returns this
// Leaf: ??_GCCombatSequenceBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B3430, length 63 bytes, thiscall, `ret 4`.
// Identity: slot 0 of vtable 0x01278FEC, whose RTTI descriptor is `.?AVCCombatSequenceBase@@` (slots 1, 2 and 15 are _purecall 0x00BFEA08).
// Callees: std::__destroy_aux<CCombatAction*> 0x008B3010 (__fastcall, the __false_type tag by reference), free 0x00BFEA14, operator delete
//   0x00BFE9BC.
// Model (agent BEH45, 2026-12-07, run uLC): the shared engine/CCombatSequenceBase.h + engine/CCombatAction.h, was a row-local class with a
//   hand-written vector and a stand-in constructor. The row defines the out-of-line virtual destructor of the retail TU (0x008B0A60, the
//   same source); its vtable store emits the vtable and this ??_G, which expands the destructor in the TU as retail does (no __forceinline
//   needed with the shared vector). FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL homes the empty tag in the flags argument slot
//   (`lea eax,[esp+8]`).
// Leaf (agent BEH45): the full mangled self (self_symbols.tsv), was its prefix.
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequenceBase.h"

CCombatSequenceBase::~CCombatSequenceBase()
{
}
