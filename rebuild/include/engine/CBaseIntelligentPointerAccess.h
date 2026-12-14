#if defined(FABLE_RETAIL_POINTER_ACCESS_PASS33) && !defined(FABLE_ENGINE_POINTER_ACCESS_H)
#define FABLE_ENGINE_POINTER_ACCESS_H
#include "engine/CBaseObjectPointer.h"
#include "engine/CIntelligentPointer.h"
// Ego_r and FableWin identify both const members. ClearData owns the final
// reference to a destroyed object and empties the observing handle.
#ifdef FABLE_RETAIL_POINTER_DTOR_PASS33
#include "fable_compiler.h"
FABLE_FORCEINLINE
#else
inline
#endif
void CBaseIntelligentPointer::ClearData() const
{
    if (PData) {
        --PData->refcount;
        if (!PData->refcount && !PData->object)
            delete PData;
        PData = 0;
    }
}
// Inline-budget: the retail targeting loops call the 54-byte out-of-line getter.
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    if (PData) {
        if (PData->object) return PData->object;
        ClearData();
    }
    return 0;
}
#endif
