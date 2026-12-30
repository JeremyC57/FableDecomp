#include "engine/CShaderResource.h"
struct C_00a5d4e0 { char pad[0x34]; unsigned long f;};
// Leaf: ?SetVertexShaderDeclaration@CShaderResource@@QAEXPBU_D3DVERTEXELEMENT9@@@Z
void CShaderResource::SetVertexShaderDeclaration(struct _D3DVERTEXELEMENT9 const * v_)
{
    C_00a5d4e0* const self = (C_00a5d4e0*)this;
    unsigned long v = (unsigned long)v_;
 self->f = v; }