// Leaf: ??0CScriptThing@@QAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}

// Fidelity: scaffolding, not retail. A default constructor has no address.
namespace {
void ReferenceActorConstruction() { CScriptThing actor; }
}
