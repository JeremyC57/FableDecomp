// CEnginePrimitiveTypeInfo::RegisterPrimitiveManager(CEnginePrimitiveManager* manager) -- asks the manager for the primitive types it supports and records it as the manager of each of those types
// Leaf: ?RegisterPrimitiveManager@CEnginePrimitiveTypeInfo@@QAEXPAVCEnginePrimitiveManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B8FAD0, 112 bytes. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CEnginePrimitiveManager::GetSupportedTypes (virtual, slot 2, +0x08), free 0x00BFEA14 (the list's buffer).
// Shape: the indexed loop counts the list again after every store (`sub ; sar 2 ; jb`); the list's inline destructor frees a buffer that is not null.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CENGINEPRIMITIVETYPELIST_ADD                // defines CEnginePrimitiveTypeList
#define FABLE_RETAIL_CENGINEPRIMITIVETYPEINFO
#define FABLE_RETAIL_CENGINEPRIMITIVETYPEINFO_REGISTER
#define FABLE_RETAIL_CENGINEPRIMITIVETYPEINFO_GETPRIMITIVEMANAGER
#include "engine/CEnginePrimitiveTypeList.h"
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CEnginePrimitiveTypeInfo.h"

void CEnginePrimitiveTypeInfo::RegisterPrimitiveManager(CEnginePrimitiveManager* manager)
{
    CEnginePrimitiveTypeList types;
    manager->GetSupportedTypes(types);
    for (unsigned long i = 0; i < types.size(); ++i)
        PrimitiveManagers[types[i]] = manager;
}
