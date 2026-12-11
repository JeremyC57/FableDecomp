#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CISTHINGCONSCIOUS_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingConscious.h"
FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing): Thing(thing) {}
inline NScript::CIsThingConscious::~CIsThingConscious() {}
NScript::CPredicateBase* NScript::CIsThingConscious::Clone() const { return new CIsThingConscious(*this); }
