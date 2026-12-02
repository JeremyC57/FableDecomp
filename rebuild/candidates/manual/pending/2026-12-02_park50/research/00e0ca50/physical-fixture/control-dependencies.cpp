#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_C3DVECTOR
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
CScriptThing::CScriptThing() {}
CScriptThing::~CScriptThing() {}
const C3DVector &CScriptThing::GetPos() const { return PImp.IsNull() ? NullCoord : PImp->GetPos(); }
bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
