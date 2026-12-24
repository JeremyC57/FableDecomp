// Leaf: ?CTCPhysicsNavigator_SetPosition@@YIXPAXHPBUVec3@@@Z

struct Vec3 { float x, y, z; };
class C3DVector;
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/CTCPhysicsBase.h"
void __fastcall CTCPhysicsNavigator_SetPosition(void* navigator, int edxpass, const Vec3* v)
{
    ((CTCPhysicsBase*)navigator)->CTCPhysicsBase::SetPosition(*(const C3DVector*)v);
    *(Vec3*)((char*)navigator + 0x89) = *v;
}
