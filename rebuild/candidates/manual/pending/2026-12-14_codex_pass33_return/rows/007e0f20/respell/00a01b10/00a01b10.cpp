// Flags: /O2 /Oy /W3
// Leaf: ??0CBaseIntelligentPointer@@QAE@XZ
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#include "engine/CBaseObjectPointer.h"
#include "engine/CIntelligentPointer.h"
#include "fable_compiler.h"
// Inline budget: the 72-byte retail deleting destructor expands both the
// ordinary destructor and ClearData. Its only calls are operator delete.
FABLE_FORCEINLINE void CBaseIntelligentPointer::ClearData() const
{
    if (PData) {
        --PData->refcount;
        if (!PData->refcount && !PData->object) delete PData;
        PData = 0;
    }
}
FABLE_FORCEINLINE CBaseIntelligentPointer::~CBaseIntelligentPointer()
{
    ClearData();
}
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0)
{
}
