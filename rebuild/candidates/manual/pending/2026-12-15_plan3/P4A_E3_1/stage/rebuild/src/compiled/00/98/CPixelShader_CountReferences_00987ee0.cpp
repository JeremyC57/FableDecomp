// CPixelShader::CountReferences(): slot 2 of CPixelShader's vftable (retail RTTI); returns the shared data's reference count.
// Leaf: ?CountReferences@CPixelShader@@EAEKXZ
// Naming (PLAN5 agent A, E3): was a local stand-in class reading [[this+4]+8]; Data (+0x04) -> ReferenceCount (+0x08), engine header.
#include "engine/CPixelShader.h"
unsigned long CPixelShader::CountReferences() { return Data->ReferenceCount; }
