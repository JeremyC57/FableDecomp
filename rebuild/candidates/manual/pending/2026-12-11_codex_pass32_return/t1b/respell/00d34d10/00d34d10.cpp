// Leaf: ??$uninitialized_fill_n@PAVCScriptThing@@IV1@@std@@YIPAVCScriptThing@@PAV1@IABV1@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"

template CScriptThing* FABLE_FASTCALL std::uninitialized_fill_n(CScriptThing*, unsigned int, const CScriptThing&);
