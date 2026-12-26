// CEnginePrimitiveManagerParticleLineGroup::~CEnginePrimitiveManagerParticleLineGroup -- release index/vertex buffers, counted shaders and shader array, then CBase; retail00bc5420,217bytes, tailjmp0099a300. PDB manager header has16byte CArray while retail has12bytes, shifting every member after array by-4. Flat shared buffer records lack lifecycle methods; local lifecycle models preserve their layouts. Calls00ac1ee0 Uninitialise,00a63200 Uninitialise,0099a300 base dtor,00bfea14 free.
// Leaf: ??1CEnginePrimitiveManagerParticleLineGroup@@UAE@XZ
// Naming wave 25 (c692 queue): CIndexBuffer::Uninitialise 0x00AC1EE0 / CVertexBufferWin32::Uninitialise 0x00A63200 (Ego_r.pdb) on the PDB
//   classes are the shared ones: engine/CEnginePrimitiveManagerParticleLineGroup.h with its typed members; the destructor is the implicit one.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY
#define FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_COPY
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_PASS22_PARTICLE_LINE_RENDER
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CEnginePrimitiveManagerParticleLineGroup.h"

namespace {
// Scaffolding, not retail: the destructor is the implicit one; a use of it makes VC7.1 write it.
void DestroyOne(CEnginePrimitiveManagerParticleLineGroup* manager) { manager->CEnginePrimitiveManagerParticleLineGroup::~CEnginePrimitiveManagerParticleLineGroup(); }
}
