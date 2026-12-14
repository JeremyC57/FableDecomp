// Leaf: ??A?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEAAVCScriptThing@@I@Z
// Flags: /O2 /Oy /W3
// Four candle loops use the non-const script handle subscript.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
template CScriptThing& std::vector<CScriptThing>::operator[](unsigned int);
