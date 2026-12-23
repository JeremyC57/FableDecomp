// CLocalDetailPrimitiveBase::RenderUpdate(const CEngineCamera&, bool, unsigned long, const CLocalDetailObjectCollectionType*, float) -- empty hook of the base class
// Leaf: ?RenderUpdate@CLocalDetailPrimitiveBase@@UAEXABVCEngineCamera@@_NKPBVCLocalDetailObjectCollectionType@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDF6D0, 3 bytes, thiscall `ret 14h`.
// Identity: slot 4 of the class tables 0x012A7DB0 (CLocalDetailPrimitiveBase), 0x012A7E04 (CLocalDetailPrimitiveMesh) and 0x012A82AC (CLocalDetailPrimitiveRepeatedMesh);
//   FableWin.pdb has the name. The override of the third derived class, slot 4 of 0x012A82D8, is the landed 0x00BFAD90 with the same signature.
// Naming: the self was ?RenderUpdate@CLocalDetailPrimitiveBase@@QAEXHHHHH@Z, a non-virtual member with five int parameters on a row-local class.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"

void CLocalDetailPrimitiveBase::RenderUpdate(const CEngineCamera&, bool, unsigned long, const CLocalDetailObjectCollectionType*, float)
{
}
