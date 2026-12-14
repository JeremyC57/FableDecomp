// Flags: /O2 /Oy /W3
// Leaf: ??1CPhysicsMeshObject@@UAE@XZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"
// The 30-byte scalar deleting destructor calls the separate destructor at 00a127d0.
#ifdef _MSC_VER
__declspec(noinline)
#endif
CPhysicsMeshObject::~CPhysicsMeshObject() {}
