// Leaf: ??0CScriptThing@@QAE@ABV0@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
class CScriptThing;
// FableWin 018F0A90 calls ReleaseData. The retail deleting slot expands its release.
template<> FABLE_FORCEINLINE CCountedPointer<CScriptThing>::~CCountedPointer()
{
    ReleaseData();
}
#include "engine/CScriptThing.h"

FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}

CScriptThing::CScriptThing(const CScriptThing& other)
    : CBaseClass(other), PImp(other.PImp)
{
}
