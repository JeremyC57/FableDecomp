#ifndef FABLE_ENGINE_CENGINEPRIMITIVETYPELIST_H
#define FABLE_ENGINE_CENGINEPRIMITIVETYPELIST_H
#ifdef FABLE_RETAIL_CENGINEPRIMITIVETYPELIST_ADD
#include "engine/CArray.h"
#include "engine/EEnginePrimitiveType.h"

// Both debug builds identify the CArray<long> base and this Add overload.
class CEnginePrimitiveTypeList : public CArray<long> {
public:
    void Add(EEnginePrimitiveType type) { push_back(type); }
};
#endif
#endif
