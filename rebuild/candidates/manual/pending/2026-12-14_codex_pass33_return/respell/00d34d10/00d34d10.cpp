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
