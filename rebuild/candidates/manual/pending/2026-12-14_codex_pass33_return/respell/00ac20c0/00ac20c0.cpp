// Leaf: ?IsBusy@CVertexBufferBase@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#include "engine/CVertexBufferBase.h"
bool CVertexBufferBase::IsBusy() const { return DoIsBusy(); }
