// CPhysicsMesh::HasNavigationLineListInfo() const -- whether the mesh was read with navigation line lists
// Leaf: ?HasNavigationLineListInfo@CPhysicsMesh@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A73CE0, 4 bytes. Reads +0xC, NavigationLineListInfo in engine/CPhysicsMesh.h.
#define FABLE_RETAIL_CPHYSICSMESH_HASNAVIGATIONLINELISTINFO
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPhysicsMesh.h"
bool CPhysicsMesh::HasNavigationLineListInfo() const { return NavigationLineListInfo; }
