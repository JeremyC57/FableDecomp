// Leaf: ?DeleteData@?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@SIXPAX@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CPredicateBase.h"

template void FABLE_FASTCALL CCountedPointer<const NScript::CPredicateBase>::DeleteData(void*);
