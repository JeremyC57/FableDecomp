// CEngineInternalPrimitiveStaticMeshFromFile::Update(const CEnginePrimitive&, unsigned long flags) -- only stores the flags
// Leaf: ?Update@CEngineInternalPrimitiveStaticMeshFromFile@@UAEXABVCEnginePrimitive@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B9D0F0.
// Identity: slot 5 of CEngineInternalPrimitiveStaticMeshFromFile's vftable 0x012A4374 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVESTATICMESHFROMFILE
#include "engine/CEngineInternalPrimitiveStaticMeshFromFile.h"
void CEngineInternalPrimitiveStaticMeshFromFile::Update(const CEnginePrimitive&, unsigned long flags)
{
    EnginePrimitiveFlags = flags;
}
