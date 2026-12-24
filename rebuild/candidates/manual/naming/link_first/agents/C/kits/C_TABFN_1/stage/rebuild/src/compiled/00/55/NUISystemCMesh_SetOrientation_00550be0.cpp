// NUISystem::CMesh::SetOrientation(CRightHandedSet&) -- store the mesh's orientation frame
// Leaf: ?SetOrientation@CMesh@NUISystem@@UAEXAAVCRightHandedSet@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00550BE0, 47 bytes, thiscall; slot 148 of the class table 0x01249F9C.
// Name: Ego_r.pdb and FableWin.pdb. No callees.
// Shape: `add ecx,174h`, then six dwords copied one member at a time through edx (the address of the member is formed once).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/NUISystem_CMesh.h"

void NUISystem::CMesh::SetOrientation(CRightHandedSet& orientation)
{
    Orientation = orientation;
}
