// std::vector<CScriptThing>::vector(const std::vector<CScriptThing>&) -- STLport copy constructor
// Leaf: ??0?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DFDE30, length 93 bytes.
// Callees: the vector base constructor @ 0x00DFDE90 (zero the three pointers, allocate n elements, set
// first/last/end), the element placement copy @ 0x008AC120 (`__fastcall`, destination in ecx, source in
// edx: store the vtable, copy the counted pointer and bump its count).
// The manifest label (CCombatWheel::ResetRings) is propagated; this body is a 12-byte-element vector copy
// (caller: CQ_TraderConflictGoodScript::AttackPeople @ 0x00DFD600; size() is the signed /12 reciprocal multiply). Shape: base-constructed with other.size() and a copied allocator (an empty temporary
// homed in the dead `other` argument slot), then the element copies into `_M_start` with other's bounds in
// callee-saved registers, and the running destination stored as `_M_finish`.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY           // calls 0x00DFDE90
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL           // calls 0x008AC120
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"

template std::vector<CScriptThing>::vector(const std::vector<CScriptThing>&);
